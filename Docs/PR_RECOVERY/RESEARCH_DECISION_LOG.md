# HUSH PR Recovery — Research and Decision Log

## Decision 001 — Use mature DAWs as workflow references, not source donors

Ardour's public manual describes a routing model with track/bus inputs and outputs, sends, inserts and monitor outputs. Its typical signal flow includes processing, fader and panner stages before a master bus. It also describes automation as parameter-specific lanes with distinct modes and curves.

HUSH should use these concepts to define testable user workflows while retaining its independent C++20 architecture and MIT repository license. Do not copy GPL implementation code from Ardour into HUSH without an explicit license review.

References:
- https://manual.ardour.org/signal-routing/
- https://manual.ardour.org/signal-routing/signal-flow/
- https://manual.ardour.org/automation/
- https://manual.ardour.org/mixing/automation/automation-lanes/

## Decision 002 — Prefer one canonical project-to-live-audio pipeline

The PR #95 `RealtimeProjectMixer` and PR #94 `RealtimeProjectAudioPipeline` overlap in their composition of track routing, a validated bus graph, a realtime bus engine host and master output.

PR #94's pipeline is the broader candidate because it also includes clip playback, transport, recording attachment, meters and bus-control APIs. It must not be merged wholesale: its code is substantially divergent from current main and requires a focused port/review. If its pipeline becomes canonical, port PR #95's explicit mapping contract/tests into it and remove the redundant wrapper.

Status: provisional; no final integration claim.

## Decision 003 — Persisted routing/automation fields require a schema-v2 compatibility contract

The current reader does not preserve arbitrary unknown fields. Older HUSH versions may load a project containing new tempo/automation/routing fields and then save it without those fields. PR #62's optional schema-v1 arrays and PR #94's schema-v1 Track::bus_id/bus-control/insert fields therefore do not establish safe backward compatibility. PR #70 explicitly proposes schema-v2 Track::bus_id, but its clip-bus renderer currently rejects schema_version 2 even though its test fixture uses version 2.

Do not merge these persisted fields as schema-v1 without an explicit preservation strategy. Define schema-v2 with v1 read compatibility, explicit upgrade behavior, v2 round-trip tests and fail-closed handling by older readers. The provisional tempo/automation implementation in PR #108 is blocked pending that design. See [SCHEMA_MIGRATION_BLOCKER.md](SCHEMA_MIGRATION_BLOCKER.md).

## Decision 004 — Security review required for project media paths

PR #94's `configure_from_project_directory()` constructs media paths by joining the project directory with each project-provided `relative_path`. The inspected code does not show a containment check rejecting absolute paths, parent-directory traversal or symlink escape.

Before integrating media loading:
- reject absolute paths and traversal components;
- canonicalize the project root and candidate path;
- verify the resolved candidate remains beneath the canonical project root;
- define symlink policy;
- impose file-size, channel-count, duration and aggregate decode-memory limits;
- test malicious paths and filesystem errors.

The current 512 MiB decoded-media cap is useful but does not replace path containment validation.

## Decision 005 — Make thread ownership explicit

PR #94 documents recording attachment/detachment as control-thread operations before/after the device runs. The raw `RecordingSession*` is read by the realtime process path. Preserve the stop/join/detach lifecycle as an enforced host contract and test it; do not permit concurrent pointer replacement while the callback is running.

Meter publication must use atomics whose lock-free behavior is checked on the target platform where strict lock-free guarantees are required. Synthetic CI does not establish hardware lock freedom or audio timing.

## Decision 006 — Keep claims evidence-scoped

- A unit test is not a physical audio-device test.
- A CI runner performance report is not target-machine qualification.
- A process-restart recovery test is not power-loss durability.
- A serialized automation lane is not automation playback.
- A recording ring and WAV writer are not a complete multitrack take/playlist/comping workflow.
- A command palette is not a full editable keymap/macro system.

Each release claim must name the exact commit, test command/configuration and artifact or be marked NOT RUN.

## Open research questions

1. Should the canonical realtime project pipeline consume live capture, decoded media, or both through explicit source objects?
2. What is the stable persisted routing contract for mono/stereo/multichannel tracks?
3. How should solo propagation behave through upstream/downstream bus graphs, especially when the master or an intermediate bus is soloed?
4. Which meter points are pre-fader, post-fader, post-insert and master output?
5. How are project edits and graph replacement serialized with recording/autosave lifecycle operations?
6. Which project-level operations are transactional and undoable, including bus/insert/route edits?
