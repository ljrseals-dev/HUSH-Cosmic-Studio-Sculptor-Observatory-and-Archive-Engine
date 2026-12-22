# HUSH PR Recovery — Architectural Research

## Research boundary

External DAW documentation is used to identify architectural concerns and expected user workflows. It is not permission to copy implementation code or to change HUSH's licensing model.

## Reference findings

### Session and project model

Ardour describes a session as the container for tracks, buses, media, processing, mix state and other session details. HUSH should continue treating project identity, serialized topology, media references and recovery state as separate but coordinated concerns.

Reference: https://manual.ardour.org/introducing-ardour/understanding-basic-concepts-and-terminology/

### Routing and signal flow

Ardour's routing documentation distinguishes track inputs/outputs, bus inputs/outputs, sends, inserts and monitor outputs. Its typical channel-strip flow places processing, fader and panner before the master bus, while allowing more complex routing.

HUSH's integration must therefore document exact tap points and channel layouts. The simplified mono-track-to-stereo-bus path in the current HUSH runtime is a foundation, not evidence of flexible multichannel I/O, plugin inserts or arbitrary patchbay routing.

References:
- https://manual.ardour.org/signal-routing/
- https://manual.ardour.org/signal-routing/signal-flow/
- https://manual.ardour.org/ardours-interface/busses-mixer-strips/

### Automation

Ardour distinguishes automation lanes, parameter identity, curve points, interpolation and automation modes such as Manual, Play, Write and Touch. Persisting tempo maps and automation points is not equivalent to implementing sample-accurate automation playback or automation recording.

References:
- https://manual.ardour.org/automation/
- https://manual.ardour.org/mixing/automation/automation-lanes/

### Architectural decisions for HUSH

1. Keep the audio callback bounded and free of allocation, locks, logging, filesystem and network I/O.
2. Perform graph construction, validation, serialization, recovery and object reclamation on control/worker threads.
3. Use explicit stable IDs for tracks, buses, routes and automation targets.
4. Reject invalid or ambiguous routing instead of inventing assignments.
5. Preserve schema-v1 compatibility unless a migration is separately specified and tested.
6. Keep offline rendering and realtime playback as distinct execution paths with shared, testable semantics where appropriate.
7. Treat meter values as measurements at named signal points; do not conflate track and master output measurements.
8. Treat recording as a worker-owned file-writing workflow fed by bounded callback capture, with explicit failure and dropped-frame reporting.
9. Keep GUI command actions and keyboard/menu/palette entry points on one command contract.
10. Keep all external references as research; no third-party source code is copied by this research document.

## HUSH-specific gaps to verify

- Whether project track-to-bus assignments are persisted or supplied only as runtime configuration.
- Whether the composed project mixer is connected to the Qt and ALSA host paths.
- Whether all meter sources are published safely from the callback.
- Whether autosave lifecycle behavior is unified and save failures are surfaced.
- Whether recording is wired from ALSA capture and GUI arm state to per-track takes.
- Whether tempo/automation persistence has a playback consumer.
- Whether clip routing is integrated into the same routing model without breaking offline renderer semantics.

These are investigation items, not assertions that the work is absent from every branch.
