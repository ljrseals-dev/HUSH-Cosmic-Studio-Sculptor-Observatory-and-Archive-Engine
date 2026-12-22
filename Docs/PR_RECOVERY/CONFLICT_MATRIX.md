# HUSH PR Recovery — Conflict and Overlap Matrix

Baseline main: `dbac9b25c1cc94ba987977d84ecb188df9da5c74`

## Confirmed GitHub conflict state

- PR #94: `mergeable=false`, `mergeable_state=dirty`.
- PR #95: `mergeable=false`, `mergeable_state=dirty`.

The remaining original PRs have diverged histories from the current main baseline. Divergence is not itself a content conflict; each PR requires fresh mergeability and content review.

## Subsystem overlap

| Subsystem | PRs | Main-branch observation | Resolution direction |
|---|---|---|---|
| Project-aware realtime routing | #94, #95, #70 | Main has a reusable track-to-bus router and bus engine, but no project-level composed path | Compare #94's broader audio pipeline with #95's smaller project mixer; select one canonical owner |
| Track bus assignment | #94, #70 | Main Track has no persisted bus_id | Resolve empty-ID fallback and schema compatibility before integrating either branch |
| Bus inserts and bus controls | #94 | Main baseline has no BusInsert model or bus mute/solo control state | Port only after graph/processor/operation-log/GUI behavior and tests are reconciled |
| Clip-to-bus routing | #70, #94 | Main has offline clip renderer but no clip-to-bus bridge or realtime clip playback | Keep offline renderer and realtime playback distinct; share validated project routing semantics |
| Recording | #74, #94 | Main already has ring buffer, streaming WAV writer, RecordingSession and take coordinator | Compare behavior and failure semantics; do not replace main's recording primitives wholesale |
| Recovery/autosave lifecycle | #82, #88, #94, #64, #67 | Main has journal, autosave policy, project-close policy and lifecycle tests, but host lifecycle integration remains open | One lifecycle owner; retain journal parsing and final-save contract fixes |
| Metering | #81, #84, #94 | Main has input/output peak counters but no complete graph-wide meter contract | Separate track, bus-input, bus-output and master measurement points |
| Track capacity | #78 | Main has performance/soak harnesses but no full capacity policy in the inspected status ledger | Verify actual model/UI/render limits and preserve later main performance changes |
| Tempo/automation persistence | #62 | Main has transport/automation foundations; persistence parity requires verification | Compare schema and round-trip behavior before porting |
| Command palette | #99, #106 | Main does not include the searchable command registry | #99 is the base command registry; #106 is an incremental project-track search feature |
| Host lifecycle and realtime test stability | #63, #64 | Main already has graph host tests and project close policy; dedicated host lifecycle contract may still be unique | Compare tests against current main before porting |

## PR #94 versus PR #95

PR #95 adds `RealtimeProjectMixer`, a small composition of:
- explicit runtime track-to-bus ID mapping;
- `RealtimeTrackBusRouter`;
- validated `BusGraph`;
- `RealtimeBusEngineHost`;
- master stereo output.

PR #94 adds `RealtimeProjectAudioPipeline`, which includes a similar routing composition and additionally attempts to integrate:
- persisted optional `Track::bus_id`;
- project media/clip playback;
- transport frame and play state;
- recording-session capture;
- track/bus controls;
- bus-input and bus-output meters;
- bus inserts and graph replacement;
- ALSA host and Qt mixer lifecycle wiring.

**Provisional architecture decision:** PR #94's pipeline is the broader candidate for the eventual canonical application-level pipeline. PR #95's smaller wrapper should not be independently merged if the pipeline is adopted; preserve its explicit mapping validation and master-output contract as tests/requirements within the canonical implementation.

This decision is provisional until PR #94's security, API compatibility, thread ownership and test gaps are resolved.

## Track bus assignment conflict: PR #70 versus PR #94

Both branches add `Track::bus_id`, but describe a different empty-ID fallback:
- PR #70: first configured bus.
- PR #94: selected project input bus (normally `capture`, otherwise first bus).

Do not choose one silently. The canonical contract should distinguish source-input routing from media/clip destination routing, or explicitly define one compatible fallback and cover it with schema-v1 regression tests. Explicit non-empty IDs must always be validated against the project's bus list.

## Current integration branch

PR #108 currently contains the PR #95-style `RealtimeProjectMixer` as a first-tranche core integration and recovery documentation. If the PR #94 pipeline is selected after full review, remove or refactor this wrapper so there is no competing project-level pipeline. Do not merge PR #108 until this decision is resolved.
