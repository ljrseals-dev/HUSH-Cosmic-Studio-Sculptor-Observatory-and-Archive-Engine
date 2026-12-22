# HUSH Open PR Inventory

Baseline main: `dbac9b25c1cc94ba987977d84ecb188df9da5c74`

The following table records the original open PRs and their branch relationship to the baseline main SHA, using GitHub compare results.

| PR | Head branch | Head SHA | Commits ahead | Commits behind | Compare status | Changed paths |
|---:|---|---|---:|---:|---|---|
| #106 | `feat/palette-project-object-search` | `319106c6191257ad98eceb25a81215374a0254f0` | 3 | 26 | diverged | workflow commands, mixer GUI, Qt interaction tests |
| #99 | `feat/pro-daw-command-palette` | `6f742dc0e263d28f17cb806c89325384d5856815` | 19 | 52 | diverged | DAW parity research, workflow commands, README, roadmap, mixer GUI/tests |
| #95 | `feat/project-integrated-realtime-mixer` | `f1e2e0f81fcfebf9b5e2397a898c7e6d413ca576` | 17 | 62 | diverged | project mixer class, CMake, status/release docs and tests |
| #94 | `feat/readme-open-implementation-gates` | `58da43d619df6af21378c07fc328dbea6ddce6ae` | 175 | 62 | diverged | broad project, mixer, recovery, recording, GUI, docs and tests |
| #88 | `feat/gui-autosave-lifecycle-integration` | `c7f104737833d3d9c4c5f6700ce878455d70c250` | 13 | 105 | diverged | GUI lifecycle, docs and Qt tests |
| #84 | `feat/live-track-peak-rms-meters` | `4486864168cf8aea4325c92232dc23c550814cbd` | 8 | 105 | diverged | track mixer/metering, GUI, docs and tests |
| #82 | `feat/gui-autosave-lifecycle` | `b757dddd26b79f5d0b030b3a6c4181467bb16ec1` | 17 | 105 | diverged | GUI lifecycle, docs, CMake and Qt tests |
| #81 | `feat/hush-live-output-meters` | `733bd3318f74a326967e2687f1576b0d8da6124f` | 7 | 105 | diverged | output metering, GUI, docs and tests |
| #78 | `feat/hush-max-tracks` | `d56330b8d05088130d4c1d42019081c2f0286ae7` | 58 | 113 | diverged | project limits, operation log, GUI, CMake, tests and CI |
| #74 | `feat/hush-0.4a-recording-foundation` | `9d4e43727e21294d44a7377c6470bc8cdc558eb2` | 15 | 140 | diverged | recording ring/session/WAV writer, CMake and tests |
| #70 | `work/clip-track-mixer-wiring` | `b55d10d4d17a2538b1c52540afc0d331846edac9` | 13 | 146 | diverged | clip-to-bus renderer, project model, CMake and tests |
| #67 | `audit/recover-after-invalid-record` | `f8bb10ef7940f24b5c80957e37e6eaf48b681842` | 4 | 172 | diverged | recovery journal and partial-write tests |
| #64 | `audit/host-final-save-contracts` | `d002b575fbcd20c6a76e3e0b12321f586a1bc8c1` | 5 | 172 | diverged | host lifecycle and final-save tests |
| #63 | `audit/fix-realtime-host-test-race` | `22bfde3685ce998fcd123b6be8cfcda6d6741528` | 2 | 172 | diverged | realtime host test and changelog |
| #62 | `feat/transport-automation-project-persistence` | `52172eac28cd7a67da7d0f77125142124b9864c4` | 13 | 172 | diverged | project model/serialization, automation tests and docs |

## Initial disposition — provisional, not final

- #94 and #95 are confirmed GitHub `dirty` merge conflicts.
- #94 is a broad cumulative branch; do not merge it wholesale. Extract only unique changes not already present on main.
- #95 contains a distinct `RealtimeProjectMixer` implementation absent from the baseline paths; review it against current routing/host APIs before porting.
- #82 and #88 overlap in GUI autosave/recovery lifecycle.
- #81 and #84 are related but distinct output-vs-track metering work.
- #99 and #106 overlap in command palette/workflow commands; preserve #99's research artifacts and inspect #106's newer project-track search behavior.
- #74, #70, #67, #64, #63, #62 and #78 require path-by-path comparison because main has advanced substantially since their merge bases.

This inventory is a snapshot. Re-enumerate open PRs and refresh head SHAs before final disposition.


## Execution update — 2026-12-22

Integration branch: `apple-cider/hush-pr-recovery-01`; tracking PR: [#108](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/pull/108).

### Completed dispositions / ports

| Original PR | Evidence and action | Current disposition |
|---:|---|---|
| #63 | Current main already contains the `first_block_done` synchronization in `tests/realtime_bus_engine_host_tests.cpp` and the changelog record | Closed as already integrated; branch preserved |
| #67 | Current main already skips invalid payloads only after record framing is validated; regression covers a later valid record | Closed as already integrated; branch preserved |
| #74 | Current main contains the recording ring, worker WAV writer, RecordingSession, take coordinator, CMake target and tests; main implementation is newer and includes worker-start/failure handling | Closed as superseded by current main; branch preserved |
| #99 | Current main has exact matching blob IDs for the command registry GUI, Qt interaction tests, workflow-command docs, completed-DAW map and Pinecone boundary review. Remaining README/ROADMAP/CHANGELOG deltas were ported to #108 | Superseded by main plus #108 documentation; keep open until #108 merges, then close as superseded |
| #106 | Project-track search by name/stable ID, track navigation, workflow docs and offscreen Qt test ported to #108 | Integrated in #108; CI pending |
| #64 | `host_lifecycle.hpp/.cpp`, final-save contract tests, CMake registration and lifecycle docs ported to #108. The helper is not yet wired into every Qt/ALSA shutdown path | Integrated in #108; CI pending; app lifecycle gate remains open |
| #62 | Provisional tempo/automation parser/model port exists in #108, but schema-v1 is not safe because older readers may drop unknown fields on save | Blocked pending schema-v2 migration design; do not merge the provisional port |

### Active integration work

| PR | Current finding | Next action |
|---:|---|---|
| #94 | Broad candidate with `RealtimeProjectAudioPipeline`, project track routing, clip playback, recording attachment, meters, bus controls/inserts and host/GUI wiring. Confirmed dirty. Media path containment and schema-v1 persisted-field compatibility are blockers | Security review, schema-v2 migration and focused port; do not merge wholesale |
| #95 | Smaller `RealtimeProjectMixer` contribution has been ported to #108. It overlaps the broader #94 pipeline | Treat as provisional; consolidate/remove if #94 pipeline is selected as canonical |
| #70 | Offline clip-to-bus renderer and schema-v2 `Track::bus_id` are unique. Test fixture uses schema_version 2 while renderer rejects anything except schema_version 1 | Fix schema mismatch; reconcile schema-v2 with #94 and #62 before port |
| #78 | Adds a configurable hard track ceiling (default 1024, maximum 4096), structural track controls and capacity checks | Review realtime/UI interactions and memory claims; port after project-level architecture decision |
| #81, #84 | Output and per-track peak/RMS metering | Reconcile measurement points with #94 bus-input/output meters; do not conflate track and bus meters |
| #82, #88 | Duplicate GUI autosave/recovery lifecycle proposals | Compare unique changes and select one lifecycle owner; #94 also has host recovery integration |

### Current #108 validation state

- Latest branch head at time of this update: `6eb15d2c1acc49d7093dd9912aad520bbc7b0872`.
- GitHub Actions for that exact head were queued; no pass/fail claim is made here.
- Earlier #108 revision `d2a86de66e4d03962bd34ebfa53cec17dc635bc2` had the initial project-mixer tranche tested; subsequent commits changed source/tests, so those results are historical only.
- Local build/tests: `NOT RUN` (container could not resolve github.com for clone; no local worktree was available).
- Hardware validation: `NOT RUN`.

Do not merge #108 while its current-head CI is missing or red, and do not merge it until the #94/#95 canonical-pipeline decision is settled.


### Latest validation refresh

- Recovery branch tip: `ab7c9bcb61abf1c1be6387ee86af5c4a1a7460b9` (documentation-only commits after the tested source/test revision).
- Core build/test/package workflow passed on source/test revision `3be4cda556aeaa6fe7037065e6387e9e444bd0fc`, run [51144004936](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/51144004936).
- The extended HUSH 0.2 matrix run [51144970317](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/51144970317) and HUSH 0.4a workflow [51144970371](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/51144970371) were queued on source/test-identical commit `85101761811dcb31e524b31787010b5f2afc6261`; they were not complete at the time of this update.
- No current-head Qt/ALSA/ASan/TSan pass is claimed. Hardware validation remains NOT RUN.
- Schema-v1 tempo/automation work is explicitly provisional and blocked pending schema-v2 migration; do not merge PR #108 until the blocker is resolved.
