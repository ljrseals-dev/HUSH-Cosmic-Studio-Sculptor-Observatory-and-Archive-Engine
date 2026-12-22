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
