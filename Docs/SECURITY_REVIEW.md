# HUSH security and privacy review

## Review scope

This is a source-baseline review of the current repository structure and the recording/persistence interfaces inspected for the Cosmic Studio integration branch. It is not a complete penetration test, dependency audit, runtime network test, or certification.

## Privacy contract

The repository documents no telemetry, analytics, automatic uploads, call-home behavior, or configure-time dependency downloads. CMake currently uses system package discovery for optional Qt 6 Widgets and ALSA; no dependency-fetch mechanism was observed in the inspected top-level CMake file.

The `hush_privacy_source_audit` CTest scans selected source markers. It is a regression tripwire only. It cannot prove zero runtime network activity, and it does not cover every transitive dependency or platform path. Runtime network observation is NOT RUN.

## Realtime safety

- The recording capture ring is bounded SPSC storage.
- Disk writing occurs on the recording worker, not in `capture()`.
- The ALSA host owns preallocated input/output buffers and invokes its callback from its worker.
- Do not add filesystem access, logging, allocation, blocking locks, network calls, or unbounded work to a device callback.
- Treat queue overflow and dropped frames as integrity failures.
- ThreadSanitizer and target-machine atomic lock-free checks remain required for the final integrated design.

The integration branch changes `RecordingSession::stop()` to fail when frames were dropped or the writer failed. These changes have not yet passed fresh CI.

## File and parser risks requiring dedicated tests

- `WavStreamWriter` opens the caller-supplied output path with truncation. The caller must use an explicit destination and must not assume the writer protects an existing file. Safe overwrite confirmation and symlink policy need application-level review.
- The current RIFF/WAVE writer rejects data beyond its RIFF size limit; RF64 is not implemented.
- Project JSON and WAV parsing need continued malformed-input, size-limit, integer-overflow, and fuzz testing.
- Media paths must be resolved beneath an approved project root before any future automatic open/copy/archive operation. Do not trust a project-relative string without canonical path containment checks.
- There is no implemented archive extraction pipeline in the inspected baseline; archive traversal behavior is therefore NOT APPLICABLE to current source, but becomes a mandatory gate if archive import is added.
- Third-party plugin loading is not implemented. Do not describe plugin isolation or sandboxing as present.

## Supply chain

Optional Qt and ALSA dependencies must be preinstalled. CI currently uses GitHub Actions references such as `actions/checkout@v4`; action commit pinning and a full transitive dependency inventory remain separate supply-chain review tasks.

## Required release evidence

- Dependency/license inventory for every shipped optional component.
- Source privacy audit output on the release commit.
- Runtime network observation on the exact target build.
- ASan/UBSan/TSan results where supported.
- Malformed project/WAV/path tests and fuzzing evidence.
- Recording disk-full, invalid-destination, interruption, and dropped-frame tests.
- Hardware callback timing, underrun, and long-duration recording reports.

No runtime privacy certification, plugin security claim, hardware qualification, or release qualification is made by this review.
