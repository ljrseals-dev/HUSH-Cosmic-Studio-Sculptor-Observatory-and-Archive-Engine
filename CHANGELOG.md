## Unreleased — schema-v1 tempo and automation persistence

- Added optional `tempo_map` and `automation_lanes` arrays without changing the schema version; older schema-v1 projects that omit them remain readable.
- Validate tempo origin/order/BPM range, unique automation lane IDs, interpolation modes and finite ordered points; reject partially parsed numeric tokens.
- Preserve escaped lane IDs/targets and double-precision tempo/beat values through JSON round trips.
- Persistence only: sample-accurate playback, parameter binding, automation recording and GUI lane editing remain unimplemented. Fresh CI is pending.

## Unreleased — host final-save lifecycle contracts\n\n- Added a reusable non-audio shutdown helper that writes the canonical project file before appending the recovery snapshot.\n- Converts project-writer exceptions into typed final-save errors and reports partial failure when journal append fails after the project file was written.\n- Added contract tests for clean shutdown, missing/throwing writers, project-file failure, journal failure and complete success.\n- Application lifecycle wiring remains open; fresh CI is pending and power-loss durability is not claimed.\n\n## Unreleased — command discoverability and project-track search

- Document the existing stable QAction registry shared by Qt mixer menus, keyboard shortcuts and the searchable Ctrl+K palette.
- Extend the palette to search project track names and stable IDs; selecting a track navigates to and selects its mixer row without mutating project state.
- Commands and track results are local-only. Clips, groups, buses and memory locations remain excluded until corresponding navigation views exist.
- Added offscreen Qt interaction coverage for track search/navigation. Fresh CI for the recovery branch is required; no hardware behavior is implied.

## Unreleased — root-level JSON member parsing

- Locate schema-v1 fields only as root-object members, not key-like text embedded inside escaped project IDs or other string values.
- Require array fields to be actual JSON arrays before scanning their records.
- Extend the round-trip regression with key-like JSON text inside the project ID.

## Unreleased — locale-independent project JSON numbers

- Serialize project floating-point fields with the classic JSON locale and parse them with std::from_chars, so a user's decimal-comma locale cannot corrupt project files or make valid values unreadable.
- Add a regression test that switches the global C++ locale to a comma decimal facet and verifies schema-v1 round-trip fidelity.

## Unreleased — project parser completeness checks

- Reject duplicate stable track IDs and incomplete/malformed array entries instead of silently dropping unrecognized records when other valid entries are present.
- Add regression coverage for duplicate track IDs and mixed valid/invalid track arrays.

## Unreleased — project JSON, recovery scan, and realtime test hardening

- Preserve quotes, backslashes, standard JSON escapes, and control characters across project IDs, track/bus names, route IDs, media paths, and clip IDs during schema-v1 round trips.
- Reject partially parsed floating-point tokens in track gain/pan, route gain, and clip gain instead of silently accepting malformed values such as `0.5.7`.
- Continue recovery after a complete, correctly framed journal record has an invalid project payload; stop only when record framing is no longer trustworthy.
- Synchronize the graph-publication stress test with the audio reader's first processing attempt so scheduler timing cannot cause a false failure.
- Added regression tests for escaped project data, malformed numeric tokens, later valid recovery snapshots, and deterministic concurrent-test startup. CI validation is required; no local build or test pass is claimed.

## Unreleased — Qt widget-to-live-engine command-path proof

- Added the `LiveTrackControlSink` control-thread seam so the real Qt mixer can be tested against a deterministic live sink without opening an ALSA device.
- Extended the offscreen Qt interaction test to assert that gain/pan preview and commit, undo/redo, mute, and solo commands change the next synthetic `RealtimeTrackMixer` block, not only the project model/history.
- Both CI workflows passed on commit `8b20a8c93218eb5468410121bde46713749153ff`: [HUSH 0.2 headless contracts](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020348) and [HUSH 0.4a recording foundation](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39695020483).
- This proves deterministic widget-to-command-queue-to-next-block behavior; it does not prove physical ALSA loopback, hardware latency, zero xruns, or full track-to-bus routing.

## Unreleased — Phase 3 runtime track-to-bus routing stage

- Added `RealtimeTrackBusRouter` to aggregate configured mono track inputs into preallocated stereo bus-input buffers.
- Track routing is configured off the audio thread; gain/pan/mute/solo changes use a bounded SPSC queue and apply at processing-block boundaries.
- Defined and tested track-stage precedence: mute wins over solo; if any track is soloed, only soloed, non-muted tracks contribute.
- Added deterministic coverage for multi-bus summing, invalid mappings and parameters, queue saturation, and block-boundary changes.
- This is not yet project-persisted or wired into the GUI/ALSA host. Schema-v2 routing persistence, full graph integration, inserts, graph-wide meters, and physical-device validation remain open. All seven GitHub Actions jobs passed in [run 39469302105](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/39469302105); hardware behavior remains unverified.

## Unreleased — GUI-to-engine mixer command-path contract

- Added a deterministic synthetic-buffer test using the production `OperationLog` and `RealtimeTrackMixer` to cover slider preview, commit, undo/redo, pan, mute/solo, and next-block output changes.
- Added stable-track-ID lookup coverage and verified that a saturated bounded queue rejects a gain commit without mutating project state or undo history.
- Registered the test in CMake and kept assertions enabled in Release builds. CI/build/CTest have not been run in this editing step; a green CI result is required. This is not Qt click-level or physical audio-device validation.

## Unreleased — closed PR #23 transport/automation follow-up

- Reused the transport, tempo-map, and beat-based automation implementation already present on `main`; did not copy the stale closed PR branch over newer fixes.
- Extended `hush_transport_automation_tests` to cover inclusive sample-rate limits, rejection of out-of-range rates and invalid/null/oversized tempo maps, and rejection of invalid automation interpolation enum values.
- Invalid configuration attempts are checked for transactional behavior: the last accepted tempo map, sample rate, and automation lane remain intact.
- This is source/test coverage only. Build and CTest have not been run in this GitHub editing workflow; CI validation is still required. GUI transport wiring, automation-to-parameter application, and project persistence remain separate work.

## Unreleased — ALSA host recovery failure reporting

- Port the CLI project/recovery entry point onto current `main` without copying the stale Gate 7 branch wholesale.
- Stop silently continuing when a recovery journal exists but cannot be read or has no valid snapshot; return exit code 2 with a stable diagnostic before ALSA startup.
- Add CTest coverage for help, argument validation, and a corrupt recovery journal that must be reported before opening an audio device.
- Project metadata loaded by this host is still not wired to live routing and the CLI has no project-edit surface. CI validation is pending.

## Unreleased — transport command queue boundary tests

- Added regression coverage for FIFO ordering across seek/stop/seek/play commands.
- Added queue-capacity coverage proving a full fixed-capacity queue rejects new commands without overwriting queued work, and that draining restores capacity.
- These checks exercise the existing transport core only; GUI/live-audio transport wiring, automation application, and persistence remain separate integration work.
- Build and CTest have not been run in this GitHub editing workflow; CI validation is required.

## Unreleased — full-range tempo conversion fix

- Replaced the `TempoMap::beat_to_sample` `llround()` conversion with extended-precision accumulation and checked rounding, allowing valid sample positions above `INT64_MAX` while rejecting values at or beyond the exclusive `2^64` bound without modifying the output argument.
- Kept sample-to-beat accumulation in extended precision to reduce avoidable precision loss for large sample positions.
- Added regression checks for valid positions above `INT64_MAX`, out-of-range rejection, and output-argument preservation.
- Source changes are committed; CI/build/CTest validation is still required. No local test pass is claimed.

# Changelog

## Unreleased — transport/automation conflict regression coverage

- Kept the current `main` transport and beat-based automation APIs as the canonical implementation; avoided reintroducing overlapping alternate headers from closed PRs.
- Expanded `hush_transport_automation_tests` to cover sample-clock saturation at `UINT64_MAX`, transactional rejection of invalid tempo-map edits, and preservation of an accepted automation lane after invalid replacement.
- These are source-level regression additions only. Build and CTest evidence must come from CI; no local test pass is claimed.

## Unreleased — voice processor audit baseline

- Documented the current realtime track mixer as gain/pan/mute/solo processing, not a broadcast voice chain.
- Added an offline benchmark harness for ten million frames in 512-frame blocks; measured results, vectorization reports, SIMD comparisons, and DSP-stage validation remain pending.
- No AVX2, broadcast-quality, 96 kHz input/resampling, or hardware-validation claim is made.

## Unreleased

- Add schema-v1-compatible media-source references and sample-positioned audio clips, with track/source reference checks, source-frame bounds validation, and persistence tests. Full arrangement rendering remains a separate step.
- Add offline RIFF/WAVE media import for PCM16 and IEEE float32 files, with bounded memory use, format validation, and decoder contract tests.
- Added MIDI CC-to-parameter mapping foundation with validation and transactional rejection tests. MIDI device I/O, learn-mode GUI, automation playback, and schema-v2 persistence remain out of scope.

Notable repository changes. This is a development changelog, not a claim of a finished DAW release.

## 0.2.0 — headless foundation

- C++20 offline CMake project with schema-v1 persistence, bus graph validation, offline/reference rendering, preallocated bus processing, and a bounded SPSC parameter queue.
- Added realtime stereo adapter and optional ALSA backend/host.
- Added recovery journal, autosave policy controller, and operation-log undo/redo primitives.
- Added optional Qt 6 mixer shell and an explicitly started ALSA live-input monitor when both GUI and ALSA options are enabled; GUI fader/pan/mute/solo edits and undo/redo enqueue bounded realtime track-mixer commands. Current live input mapping is limited to stereo capture channels on the first two tracks.
- Added CI for default C++20, ALSA-enabled, Qt 6 GUI, combined Qt + ALSA live-mixer build, ASan, and TSan configurations.
- Added release-gate ledger and documented unverified hardware/performance/durability gates.

## Unreleased — offline project bus-to-WAV export

- Connected schema-v1 project bus/route validation and the offline bus renderer to PCM16/float32 WAV output through an explicit selected output bus.
- Added contract coverage for routing-to-WAV samples and invalid output-bus/project cases. CI validation is pending; this does not yet load media files or render an arrangement timeline.

## Unreleased — Phase 1–7 execution tooling

- Added configurable synthetic routing benchmark and headless mixer/recovery-journal soak executables with JSON output.
- Added recovery journal tests for interrupted record headers and truncated payloads. These additions have not yet been run in this session; performance and soak reports remain outstanding.

## Unreleased — repository hygiene

- Added tracked-file, historical rename, and archive audit in `Docs/REPO_AUDIT.md`.
- Removed four malformed 2-byte ZIP placeholders and the unreferenced `images/1792375771560.jpg`.
- Preserved two non-empty archives whose full contents could not be verified; they remain explicit audit debt and must not be treated as source dependencies.
- Added artifact ignore rules, contribution guidance, and security reporting policy.
- Published history remains intact; no filter-repo, force-push, or history rewrite was performed.

## Unreleased — GUI live mixer wiring

- Made bounded-queue rejection transactional for GUI edits, undo, and redo; failed enqueue no longer advances project state/history.
- Added `RealtimeBusEngineHost` to publish fully configured bus-engine snapshots off the audio callback and defer retired graph destruction until the reader guard is clear; added concurrent processing/publication coverage. CI and sanitizer results for this new host are pending.

- Made live GUI edits, undo, and redo transactional with respect to bounded-queue acceptance: if the queue is full, the operation is not committed to project state/history and the UI restores canonical values.

- Expanded realtime track-mixer tests for non-finite values, invalid track indices, upper/lower bounds, block-boundary output changes, and queue saturation. Qt interaction and physical loopback tests remain open.

- Connected GUI model edits and undo/redo to the preconfigured realtime track mixer through its bounded SPSC queue.
- Added explicit Start/Stop Live ALSA controls; callback buffers are prepared before start and backend shutdown joins the callback before releasing mixer state.
- Documented the current limitation: stereo capture channels feed only the first two tracks; full track-source routing, GUI interaction tests, loopback, and hardware/soak validation remain outstanding.

## Unreleased — MIDI CC mapping foundation

- Added a fixed-capacity MIDI CC-to-parameter mapper with channel/controller validation, linear range scaling, optional inversion, and duplicate-source rejection.
- Added contract tests for mapping endpoints, invalid MIDI events/configuration, and preservation of the previous map after rejected updates.
- MIDI device I/O, learn-mode GUI, parameter command delivery, automation playback, and schema-v2 persistence remain outside this increment. Tests have not yet been run in this environment.


## 0.3a research branch — 2026-10-20

- Added an isolated arrangement/clip model, validated plugin-editor parameter model, MIDI 1.0 byte parser, bounded realtime recording-capture queue, deterministic voice-command text parser, and contract tests.
- These are integration foundations, not claims of a completed third-party plugin host, hardware MIDI backend, recording-to-file lifecycle, Qt arrangement UI, or speech-recognition engine.


## Unreleased — HUSH 0.4a recording foundation

- Added a preallocated single-producer/single-consumer interleaved-float capture ring with allocation-free capture/drain operations and explicit dropped-frame accounting.
- Added contract tests for capacity validation, whole-frame behavior, wraparound, overflow, and mono/stereo sample order.
- This is a capture-buffer foundation only; disk-writer thread, WAV finalization, take/playlist model, punch, comping, crossfades, latency compensation, and device-to-file integration remain open.


## Unreleased — Phase 5 performance/soak gate hardening

- Added configurable p99 block-processing budget and sampled timing statistics to the 500-track mixer benchmark; JSON now reports pass/fail and exits non-zero when the budget is exceeded.
- Added configurable positive RSS-drift threshold to the synthetic headless soak; JSON reports threshold and pass/fail and exits non-zero when exceeded.
- Registered a short CTest smoke test for both harnesses and documented full-duration commands and evidence requirements.
- Full 500-track qualification and the eight-hour soak remain unrun until machine-specific reports are produced; no hardware validation is claimed.
## Unreleased — recording-session integrity handling

- The recording worker now waits for writer startup through its condition variable rather than a sleep/poll loop.
- A disk-write failure stops the consumer instead of repeatedly draining and discarding queued audio.
- `RecordingSession::stop()` now fails when the worker failed or any capture frames were dropped, and returns an explicit dropped-frame integrity error when applicable.
- These changes are source-written only in this commit. Local compilation, CTest, sanitizer runs, and hardware recording validation are NOT RUN.
