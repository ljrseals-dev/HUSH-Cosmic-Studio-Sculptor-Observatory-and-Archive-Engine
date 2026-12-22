# HUSH 0.4a — recording foundation

## Implemented source

The current `main` tree contains the following recording primitives:

- `RecordingRingBuffer`: preallocated SPSC interleaved-float capture storage. The capture producer accepts complete frames without allocation, locks, logging, or file I/O. Overflow is counted as dropped frames.
- `WavStreamWriter`: worker-side incremental IEEE-float RIFF/WAVE writer with final header patching. RF64 and files beyond the RIFF size limit are not supported.
- `RecordingSession`: owns the capture ring, preallocated worker scratch, a disk-consumer thread, drain/stop lifecycle, and frame/drop counters.
- `take_coordinator.hpp`: transactional assignment of one project-scoped take identity to a set of clips recorded in the same pass.

The recording session is a single interleaved stream with up to eight channels. It is not a complete per-track multitrack recorder or take-playlist/comping implementation.

## Thread ownership

1. Configure and start the session from a control thread before enabling capture.
2. Call `capture()` only from the single capture/audio producer.
3. The worker drains the ring and performs all WAV file I/O.
4. Call `stop()` from a control thread. It stops accepting frames, drains queued frames when the writer remains healthy, finalizes the WAV header, and joins the worker.
5. A failed writer or any nonzero dropped-frame count makes `stop()` return false. A caller must not mark such a take complete.
6. Never call `start()`, `stop()`, or file-writing APIs from the realtime callback.

The worker's condition-variable wait is outside the capture callback. The capture ring remains bounded and nonblocking.

## Current limitations

The following are not established by these primitives:

- ALSA capture callback-to-`RecordingSession::capture()` integration and GUI track arming.
- Independent per-track streams and synchronized multitrack takes.
- Persisted take playlists, active-take selection, comping, punch-in/out, and pre/post-roll.
- Input monitoring, loopback latency measurement, or latency compensation.
- Recording interruption recovery that reconstructs a valid take after process/device failure.
- RF64 or segmented rollover for recordings that exceed the RIFF/WAVE size limit.
- Physical-device recording integrity, 8-track × 10-minute acceptance, or long-duration stability.

These remain open gates. No hardware or release qualification is implied by source presence or unit-test coverage.
