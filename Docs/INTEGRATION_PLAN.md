# HUSH Cosmic Studio integration plan

## Governing rule

Integrate existing code before introducing new modules. Keep the core independent of Qt and ALSA. Do not mark a stage complete on source presence alone. The branch must be tested by CI, and hardware-dependent claims require named-device evidence.

## Work order

### 1. Recording reliability and device integration

- Preserve the bounded capture ring and disk worker.
- Make writer startup, disk failure, stop, and dropped-frame outcomes explicit.
- Connect the ALSA capture callback to a preallocated recording handoff without filesystem work in the callback.
- Define one capture producer and one disk consumer; document channel and frame ownership.
- Add explicit track arm/source mapping on the control side.
- Persist completed takes only after a successful finalized file and integrity check.
- Add deterministic worker-failure and overflow tests before attempting multitrack behavior.

### 2. Project-integrated routing

- Review the open clip-to-bus work (PR #70) and project-mixer work (PR #95) before duplicating either.
- Reconcile stable track IDs, bus assignments, schema compatibility, and the existing graph publisher.
- Compose the track router and bus engine under one immutable runtime snapshot.
- Keep all allocations and topology changes on the control thread.
- Prove track/bus/master output, mute/solo precedence, queue rejection, and graph reclamation with synthetic buffers and sanitizers.
- Only then connect the ALSA host and Qt controls.

### 3. Arrangement and transport

- Keep integer sample/frame positions as the canonical audio timeline.
- Add explicit tempo-map/meter/marker structures only with versioned persistence and migration fixtures.
- Add non-destructive clip edit operations and undo/redo transactions.
- Connect offline decoded clip rendering to bus rendering.
- Do not claim realtime clip playback until a bounded preallocated source-buffer design exists.

### 4. Effects and MIDI

- First implement a small built-in DSP interface and a few deterministic effects with parameter validation.
- Define state serialization and bounded parameter publication before GUI controls.
- Review plugin format licensing and isolation requirements before any third-party host.
- Keep MIDI device dependencies optional; implement parsing, queueing, recording, editing, and playback as separately testable stages.

### 5. Sculptor workspace

- Evolve the existing Qt mixer rather than replacing it.
- Connect each visible control to a tested engine command.
- Add panels only when the underlying model/engine capability exists.
- Persist workspace preferences separately from project audio state.
- Test with Qt offscreen and an injected deterministic engine sink.

### 6. Observatory

- Add preallocated callback timing samples and bounded counters.
- Publish metrics to a non-realtime consumer; never format strings or write files in the callback.
- Define percentile calculation/window semantics and distinguish measurements from estimates.
- Surface device state, xrun counters, dropped frames, routing validation, and recovery status.
- Add load tests and sanitizer coverage before presenting performance claims.

### 7. Archive

- Define project catalog and manifest formats before asset indexing.
- Hash assets on a worker/control thread; verify before restore.
- Reject path traversal and unsafe symlink targets; never extract over source assets.
- Make backup destination and retention actions explicit.
- Test corrupted manifests, missing media, duplicate content, interrupted backups, and restore verification.

## Current branch slice

The current integration branch hardens the existing recording session so that startup waits on a condition variable, disk-write failure stops the consumer, and dropped frames make `stop()` fail. Documentation is being reconciled with the code that is already on main. This is not completion of the full recording or studio workflow; fresh CI is required.
