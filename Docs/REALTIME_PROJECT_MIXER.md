# Realtime Project Mixer

## Purpose

`RealtimeProjectMixer` composes the existing project bus graph, preallocated `RealtimeTrackBusRouter`, and guarded `RealtimeBusEngineHost` into one explicit project-to-master processing path.

## Control-thread setup

The caller supplies one bus ID for every project track and the master bus ID. This is explicit because schema-v1 `Track` records do not persist a `bus_id`; the runtime must not invent track routing.

Configuration validates stable track IDs, track gain/pan ranges, every bus assignment, the project bus graph and master-bus identity. It prepares routing scratch and initial track-control snapshots before processing starts.

## Audio-thread processing

The current API accepts one predecoded mono buffer per project track. It aggregates tracks into preallocated stereo bus inputs, processes the validated bus graph, and copies the selected master bus to planar stereo outputs.

The process path is intended to perform no allocation, locking, logging, filesystem access or network I/O. `configure()`, `enqueue_track_control()` and `reclaim_retired()` are control-thread operations. Stop and join the audio reader before destroying the mixer or changing topology.

If the processor reports an invalid input count, it silences the supplied output frame range. For unconfigured or oversized calls, it does not write output because the valid extent cannot be inferred; a device adapter must silence its complete device buffer on every failed status.

## Tests

`hush_realtime_project_mixer_tests` covers:
- explicit track-to-bus mapping and rejection of unknown bus IDs;
- master-bus validation;
- two-bus summing to the master;
- stable-ID gain/pan/mute/solo updates at block boundaries;
- mute-over-solo behavior;
- invalid input count and frame-capacity rejection.

## Limits — not release-qualified

- Track-to-bus assignment is supplied at runtime; schema-v1 persistence is unchanged.
- This API currently accepts mono track buffers and emits stereo master output.
- The optional Qt GUI and ALSA host are not yet wired through this composed mixer.
- Inserts, sends from tracks, multichannel flexible I/O, graph-wide meters, and complete cross-bus mute/solo semantics are not implemented here.
- Fresh CI for the integration branch is pending.
- Physical-device latency, xrun, lock-free-atomic and long-duration qualification are NOT RUN.

This component is an integration foundation, not evidence that HUSH is a finished DAW.
