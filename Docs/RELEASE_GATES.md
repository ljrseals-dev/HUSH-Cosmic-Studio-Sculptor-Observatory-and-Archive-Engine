# Release gate ledger

This ledger distinguishes source/CI evidence from tests that require a real target machine. A green compile is not evidence of latency, zero xruns, or long-duration stability.

| Gate | Current evidence | Status |
|---|---|---|
| C++20 headless configure/build/contracts | GitHub Actions [run 39273263409](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39273263409), job `linux-cxx20` | Pass on tested revision; re-run after subsequent commits |
| ALSA-enabled configure/build/contracts | Same run, job `linux-alsa-enabled`; compile/contracts only | Pass on tested revision; not hardware validation |
| Qt 6 mixer configure/build/contracts | [Run 39695020348](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020348), job `linux-qt6-mixer-gui` | Pass; includes offscreen Qt interaction test against an injected live sink |
| Qt 6 + ALSA live mixer | Same run, job `linux-qt6-alsa-live-mixer` | Pass on tested revision; audible hardware/loopback verification remains open |
| ASan instrumented CI | Same run, job `linux-asan` | Pass on tested revision; production graph-swap integration/stress remains open |
| TSan instrumented CI | Same run, job `linux-tsan` | Pass on tested revision; production graph-swap integration/race coverage remains open |
| Repository artifact hygiene | Same run, job `repo-artifact-hygiene` | Pass on tested revision; legacy ZIP disposition still requires content review |
| GUI-to-live-engine command path | `LiveTrackControlSink` is used by the Qt handlers and the production ALSA mixer; offscreen Qt tests inject a deterministic sink backed by `RealtimeTrackMixer` and assert next-block samples for preview/commit, undo/redo, mute, and solo | Synthetic widget-to-engine command path passes in [run 39695020348](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020348); physical loopback, CLI parity, and target-device checks remain open |
| GUI fader command applies at audio block boundary | Qt widget handlers send bounded commands through the injectable sink; the synthetic sink processes a block using `RealtimeTrackMixer` and tests output changes | Pass in [run 39695020348](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020348); real-device loopback and timing remain open |
| Safe graph swap and deferred reclamation | `RealtimeBusEngineHost` publishes configured snapshots off-callback; the ALSA host now routes its callback through a preallocated host adapter. A concurrent adapter/graph-replacement test is registered in CMake | Earlier engine-host tests passed in [run 39274233768](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39274233768); this branch's adapter test awaits fresh CI, and target-device validation remains open |
| Tempo and automation persistence | Additive schema-v1 `tempo_map` and `automation_lanes` with finite/ordered beat validation, BPM bounds, interpolation validation and full numeric-token parsing; legacy schema-v1 files without the arrays remain readable | Source and contract tests added to PR #108; fresh CI pending; live playback, parameter binding and GUI editing remain open |
| Full track/bus/master routing, insert and solo/mute behavior | `RealtimeProjectMixer` now composes explicit runtime track→bus mapping, `RealtimeTrackBusRouter`, validated project topology and guarded master output; contract test registered. Assignment persistence, Qt/ALSA host wiring, inserts, graph-wide meters and flexible multichannel routing remain open | Partial; fresh CI for `apple-cider/hush-pr-recovery-01` pending; hardware validation NOT RUN |
| GUI meter and xrun polling | GUI polls callback/recovery counters from the ALSA backend; peak/RMS meters are not implemented | Partial; target-device verification open |
| ALSA terminal worker failure reporting | Backend exposes lock-free capture/playback terminal-failure category and raw recovery status; host emits `HUSH_ALSA_WORKER_FAILED` and exits 3 after unrecoverable stream errors | Source change committed on `feat/alsa-terminal-failure-status`; fresh CI and injected/device failure verification required |
| ALSA hardware startup/shutdown and callback timing | No target-device artifact attached | Open |
| 60-minute zero-xrun run | No target-device artifact attached | Open |
| Loopback latency and underrun injection | No measurement report | Open |
| 500-track performance budget | `tools/hush_routing_benchmark.cpp` reports p95/p99/max and enforces a 2666.667 µs default budget; CTest smoke test plus a 10-second 500-track CI job uploads a metadata-rich JSON artifact | CI regression evidence added; shared-runner report is not target-machine qualification; full-duration target report still required |
| 8-hour soak and memory-drift bound | `tools/hush_headless_soak.cpp` now enforces a configurable positive RSS-drift threshold (default 64 MiB); CTest smoke test checks JSON status and journal write | Threshold enforcement implemented; fresh CI and 28,800-second report still required |
| Process-crash recovery | Completed-record restart and truncated-tail behavior have existing coverage | Partial; power-loss durability not claimed |
| Partial-write fault injection | `tests/recovery_partial_write_tests.cpp` includes interrupted-header and truncated-payload cases; CI passed these in run 39255426377 | Pass on tested revision; power-loss durability not claimed |
| Final-save helper contract | `finalize_dirty_project()` writes the canonical project file before appending the recovery snapshot; tests cover clean, missing/throwing writer, project-write failure, journal failure and full success | Partial; helper/test source registered, fresh CI pending; GUI/ALSA shutdown wiring remains open |\n| Autosave lifecycle | Scheduling policy exists; application lifecycle and save-failure surfacing are not integrated | Open |
| Legacy ZIP disposition | Committed ZIP remains; content has not yet been reviewed in this gate ledger | Open; do not delete or relocate before review |

## Report requirements

Target-machine reports should be JSON and include at least: commit SHA, OS/kernel, CPU, audio interface and driver, sample rate, period size, duration, xrun count, latency method/results, memory measurements, test command, and pass/fail. Missing hardware metadata or an unrun gate must be marked `not_run`, never inferred as passing.

See [PHASE_1_TO_7_EXECUTION.md](PHASE_1_TO_7_EXECUTION.md) for the seven-phase completion ledger.


## HUSH 0.4a recording gates

| Gate | Evidence | Status |
|---|---|---|
| Capture ring, disk worker, streaming WAV, and session lifecycle | Main contains a bounded SPSC ring, worker-side WAV writer, and single-stream `RecordingSession`; existing contract tests cover capture, finalization, sample order, and ring overflow accounting | Source and prior CI evidence exist; the current branch's fail-closed dropped-frame changes need fresh CI; ALSA callback/GUI arming remains open |
| Transactional take identity | `assign_recording_take` validates and assigns one identity to staged clips from a simultaneous pass; contract test registered in CMake | Source present on main; fresh CI for this branch required |
|
| 8 tracks × 10 minutes, sample-accurate lengths, no dropped frames | No qualifying run | Open |
| Punch accuracy ±1 sample, latency compensation/loopback | No device measurement | Open |


## Phase 5 harness contract

See [PERFORMANCE_SOAK_GATE.md](PERFORMANCE_SOAK_GATE.md) for commands, JSON fields, thresholds, exit codes, and the distinction between smoke coverage and qualifying long-duration evidence. Both tools explicitly report `hardware_audio_test: false`.
