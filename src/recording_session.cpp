#include "hush/recording_session.hpp"
#include "hush/wav_stream_writer.hpp"

#include <chrono>
#include <span>
#include <string>

namespace hush {

RecordingSession::~RecordingSession() {
    std::string ignored;
    (void)stop(&ignored);
}

bool RecordingSession::start(const std::filesystem::path& path,
                             std::uint32_t rate,
                             std::uint16_t channels,
                             std::size_t capacity,
                             std::size_t chunk,
                             std::string* error) {
    if (error) error->clear();
    if (worker_.joinable() || accepting_.load(std::memory_order_acquire)) {
        if (error) *error = "Recording session already active.";
        return false;
    }
    if (rate == 0U || channels == 0U || channels > 8U || chunk == 0U ||
        chunk > static_cast<std::size_t>(-1) / channels) {
        if (error) *error = "Invalid recording configuration.";
        return false;
    }
    if (!ring_.configure(capacity, channels)) {
        if (error) *error = "Could not configure capture ring.";
        return false;
    }
    try {
        scratch_.assign(chunk * channels, 0.0F);
    } catch (...) {
        if (error) *error = "Could not allocate worker scratch.";
        return false;
    }

    {
        std::lock_guard lock(mutex_);
        error_.clear();
    }
    sample_rate_ = rate;
    channels_ = channels;
    frames_written_.store(0U, std::memory_order_relaxed);
    stopping_.store(false, std::memory_order_relaxed);
    ready_.store(false, std::memory_order_relaxed);
    opened_.store(false, std::memory_order_relaxed);
    worker_failed_.store(false, std::memory_order_relaxed);

    try {
        worker_ = std::thread(&RecordingSession::worker_main, this, path);
    } catch (...) {
        if (error) *error = "Could not create recording worker thread.";
        return false;
    }

    // Wait on the same condition variable used by the worker. The predicate
    // handles notification-before-wait and avoids polling/sleeping on startup.
    {
        std::unique_lock lock(mutex_);
        wake_.wait(lock, [this] {
            return ready_.load(std::memory_order_acquire);
        });
    }

    if (!opened_.load(std::memory_order_acquire)) {
        if (worker_.joinable()) worker_.join();
        if (error) *error = last_error();
        return false;
    }

    accepting_.store(true, std::memory_order_release);
    return true;
}

std::size_t RecordingSession::capture(std::span<const float> samples) noexcept {
    if (!accepting_.load(std::memory_order_acquire)) return 0U;
    return ring_.capture(samples);
}

void RecordingSession::worker_main(std::filesystem::path path) noexcept {
    WavStreamWriter writer;
    std::string error;
    const bool opened = writer.open(path, sample_rate_, channels_, &error);
    if (!opened) {
        std::lock_guard lock(mutex_);
        error_ = error;
        worker_failed_.store(true, std::memory_order_release);
    }

    opened_.store(opened, std::memory_order_release);
    ready_.store(true, std::memory_order_release);
    wake_.notify_all();
    if (!opened) return;

    for (;;) {
        const auto frames = ring_.drain(scratch_);
        if (frames != 0U) {
            if (!writer.write_frames(scratch_.data(), frames, &error)) {
                {
                    std::lock_guard lock(mutex_);
                    error_ = error;
                }
                worker_failed_.store(true, std::memory_order_release);
                accepting_.store(false, std::memory_order_release);
                stopping_.store(true, std::memory_order_release);
                // The destination has failed. Do not keep draining and
                // discarding queued audio as though it were being preserved.
                break;
            }
            frames_written_.fetch_add(frames, std::memory_order_release);
        }

        if (stopping_.load(std::memory_order_acquire) &&
            ring_.frames_available() == 0U) {
            break;
        }

        if (frames == 0U) {
            std::unique_lock lock(mutex_);
            wake_.wait_for(lock, std::chrono::milliseconds(2), [this] {
                return stopping_.load(std::memory_order_acquire) ||
                       ring_.frames_available() != 0U;
            });
        }
    }

    if (!writer.finalize(&error)) {
        std::lock_guard lock(mutex_);
        if (error_.empty()) error_ = error;
        worker_failed_.store(true, std::memory_order_release);
    }
}

bool RecordingSession::stop(std::string* error) {
    if (error) error->clear();

    accepting_.store(false, std::memory_order_release);
    stopping_.store(true, std::memory_order_release);
    wake_.notify_one();
    if (worker_.joinable()) worker_.join();

    const auto dropped = ring_.dropped_frames();
    const auto worker_error = last_error();
    const bool ok = !worker_failed_.load(std::memory_order_acquire) &&
                    worker_error.empty() && dropped == 0U;
    if (!ok && error) {
        if (!worker_error.empty()) {
            *error = worker_error;
        } else if (dropped != 0U) {
            *error = "Recording incomplete: dropped " + std::to_string(dropped) +
                     " frame(s); the take must not be treated as complete.";
        } else {
            *error = "Recording worker failed.";
        }
    }
    return ok;
}

std::string RecordingSession::last_error() const {
    std::lock_guard lock(mutex_);
    return error_;
}

} // namespace hush
