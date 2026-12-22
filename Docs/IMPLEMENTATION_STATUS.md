# HUSH implementation status

## Implemented and covered by contract tests/CI
- [x] C++20 offline CMake build definition.
- [x] Schema-v1 project model and JSON round-trip for tracks, buses, and routes; older schema-v1 files without bus/route arrays remain readable.
- [x] Bus-routing validation at project-load boundary, including unknown endpoints, duplicate/empty IDs, self-routes, invalid gain, and cycles.
- [x] Append-only recovery journal with length-framed full-project snapshots and truncated-tail recovery.
- [x] Autosave scheduling policy; caller must poll from a non-audio thread.
- [x] Invertible operation-log primitives and undo/redo tests.
- [x] Bus graph validation, send tap metadata, deterministic offline/reference rendering.
- [x] Fixed-capacity SPSC parameter queue and preallocated bus processor.
- [x] RealtimeBusEngine applies queued fader changes at processing-block boundaries.
- [x] Interleaved-stereo audio adapter with preallocated scratch.
- [x] Optional ALSA backend/host compiles and contract tests run in CI; this is not hardware validation. Unrecoverable capture/playback recovery now records a lock-free terminal-failure category and raw ALSA status; the host reports the failed side and exits with code 3 after joining the worker. Fresh CI and injected/device failure verification remain pending.
- [x] Optional Qt 6 mixer shell and combined Qt + ALSA target are implemented in source; the live monitor is explicitly started by the user and GUI edits/undo/redo enqueue bounded realtime track-mixer commands. Queue rejection now happens before project/history mutation, and the UI restores canonical values after rejection. Core tests cover block-boundary application, saturation, invalid indices, non-finite values, and range rejection. All seven jobs passed on the code/test revision in [CI run 39273263409](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39273263409), including Qt + ALSA, ASan, TSan, and artifact hygiene. A later commit updates only evidence documentation. Hardware validation is not implied.
- [x] `hush_gui_engine_command_path_tests` exercises preview, commit, undo/redo, pan, mute/solo, stable-ID lookup, and queue-full transactional rejection through production project/history/mixer APIs. It is headless core coverage, not actual Qt widget-click or physical loopback evidence; CI for this new target is pending.
- [x] `RealtimeGraphPublisher` now fails closed on overlapping reader guards and defers retired snapshot destruction to the control thread. Added `RealtimeBusEngineHost`, which builds/validates a replacement `RealtimeBusEngine` off the callback, publishes the immutable runtime snapshot, holds a reader guard through processing/output copy, and preserves the active graph on invalid replacement. Added an engine-integrated concurrent graph-swap test; all seven jobs passed in [CI run 39274233768](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39274233768), including ASan and TSan.
- [x] Repository hygiene files: .gitignore, CHANGELOG.md, ROADMAP.md, and RELEASE_GATES.md.

## Open gates — do not claim complete
- [x] Added additive schema-v1 `tempo_map` and `automation_lanes` persistence, strict beat/BPM/interpolation/point validation, escaped-string handling and double-precision round-trip tests. Fresh CI for this integration branch is pending. This is persistence only; automation playback, recording, GUI editing and realtime parameter binding remain open. See [TEMPO_AUTOMATION_PERSISTENCE.md](TEMPO_AUTOMATION_PERSISTENCE.md).
- [x] Extended `hush_qt_mixer_interaction_tests` with an injected `LiveTrackControlSink`. The real `MixerWindow` handlers now send preview/commit/undo/redo/mute/solo values through the same sink interface used by the optional ALSA `LiveMixer`; the fake sink queues commands into `RealtimeTrackMixer` and the test asserts resulting next-block samples. Both workflows passed on commit `8b20a8c93218eb5468410121bde46713749153ff` ([headless contracts](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020348), [0.4a foundation](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020483)). This is deterministic synthetic-buffer integration, not physical ALSA loopback; GUI/CLI parity remains open.
- [ ] The ALSA host uses `RealtimeBusEngineHost` through `RealtimeBusEngineHostAudioAdapter`, with a concurrent same-topology graph-replacement adapter test registered in CMake. CI evidence exists for prior revisions; real-device lifecycle validation remains separate.
- [ ] Full project-integrated track-to-bus/master routing, insert placement, cross-bus mute/solo behavior, and graph-wide peak/RMS meters remain open. A new `RealtimeProjectMixer` composes explicit runtime track→bus assignments, `RealtimeTrackBusRouter`, validated project buses/routes, and guarded master output; `hush_realtime_project_mixer_tests` is registered. This is a partial core integration only: assignments are not persisted, Qt/ALSA host wiring and inserts/meters remain open, and fresh CI is pending. See [REALTIME_PROJECT_MIXER.md](REALTIME_PROJECT_MIXER.md).
- [x] Added `RealtimeTrackBusRouter`, a preallocated runtime stage that maps mono tracks into stereo bus-input buffers using a control-thread mapping, bounded SPSC parameter snapshots, block-boundary gain/pan/mute/solo updates, and no process-time allocation/locking/I/O. Deterministic tests cover two-bus summing, invalid mapping/control rejection, queue saturation, block updates, and mute-over-solo precedence. All seven jobs passed in [CI run 39469302105](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39469302105). It is not yet connected to schema persistence, the GUI, or the published ALSA host; CI does not establish physical-device behavior.
- [ ] ASan/TSan passed for the latest source/test revision in [run 39273263409](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39273263409); production graph-swap integration and its race coverage remain open.
- [ ] Real-device ALSA startup/shutdown, callback timing, lock-free atomics verification on target, and xrun reporting.
- [ ] 60-minute zero-xrun run, loopback latency, and underrun injection on a named target device.
- [x] Performance harness now enforces a configurable p99 mixer-block processing budget and emits sampled p95/p99/max JSON; CTest smoke coverage added, fresh CI pending. The qualifying 500-track report is still open.
- [x] Soak harness now enforces a configurable positive RSS-drift bound and emits threshold/result JSON; CTest smoke coverage added, fresh CI pending. The 8-hour report is still open.
- [ ] Power-loss durability: explicitly not claimed. Current coverage is process-restart recovery of completed records and truncated-tail handling.
- [x] Added `finalize_dirty_project()` as a reusable non-audio shutdown helper with contract tests for clean shutdown, missing/throwing writers, project-file failure, journal failure after project-file success, and full success. It is not yet wired into every Qt/ALSA shutdown path; application lifecycle integration remains open. Fresh CI for this branch is pending. See [HOST_LIFECYCLE.md](HOST_LIFECYCLE.md).
- [ ] Autosave controller integrated into an application lifecycle with save-failure surfacing.
- [ ] Review the contents and intended disposition of the committed `hush-daw-codex-hush-processor-integration-starter (1).zip`; do not delete or relocate it before review.
- [ ] Optional JACK/PipeWire backends and preservation of historical 0.1.0 tests are not present in this source archive.

A green CI job establishes only the configuration and tests that actually ran. It does not prove hardware latency, zero xruns, soak stability, or release readiness.


## Recording milestone 0.4a

- [x] Preallocated SPSC capture ring with whole-frame overflow accounting.
- [x] Worker-side streaming IEEE-float WAV writer and RIFF header finalization.
- [x] Single-stream `RecordingSession` with preallocated drain scratch and control-thread start/stop.
- [x] Transactional project take-identity coordinator for staged clips.
- [ ] ALSA capture callback and GUI track-arm integration; per-track multitrack capture and take playlists remain open.
- [ ] Punch/comping/crossfades, latency measurement/compensation, interruption recovery, and RF64/segmented rollover remain open.
- [ ] Dropped-frame stop-failure and worker-startup changes on the integration branch require fresh CI; physical-device and long-duration tests remain NOT RUN.
