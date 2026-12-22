# HUSH architecture baseline

## Scope

This document describes the source architecture present on `main` at baseline commit `4b62625bb48abdc50d1552b74b8b7b7ba5991bb4`. It is not a claim that HUSH is a complete DAW.

## Build targets

The current CMake project builds one principal `hush_core` library. It contains project/persistence, operation history, offline renderers, bus processing, realtime adapters, transport/automation, MIDI foundations, recovery/autosave, WAV I/O, and recording foundations.

Optional targets are:
- `hush_alsa_backend` and `hush_alsa_realtime_host` when `HUSH_ENABLE_ALSA=ON` on Linux.
- `hush_mixer_gui` when `HUSH_BUILD_GUI=ON`, using Qt 6 Widgets.
- Offline benchmark/soak executables when `HUSH_BUILD_STRESS_TOOLS=ON`.

The proposed future subsystem names in the Cosmic Studio prompt are boundaries to work toward, not current CMake targets. Do not create empty libraries or rename existing public interfaces merely to match those names.

## Existing source responsibilities

| Area | Current source/interface |
|---|---|
| Project model and JSON | `include/hush/project.hpp`, `src/project.cpp` |
| Operation history | `include/hush/operation_log.hpp`, `src/operation_log.cpp` |
| Bus topology and offline rendering | `bus_graph.*`, `bus_renderer.*`, `clip_renderer.*` |
| Realtime processing | `preallocated_bus_processor.*`, `realtime_bus_engine.*`, `realtime_bus_engine_host.*` |
| Track mixer/routing | `realtime_track_mixer.*`, `realtime_track_bus_router.*`, `mixer_engine_bridge.*` |
| Transport and automation | `transport_engine.*`, `automation_lane.*` |
| MIDI foundations | `midi_learn.*`, `mpe_expression.*` |
| Recording | `recording_ring_buffer.*`, `recording_session.*`, `wav_stream_writer.*`, `take_coordinator.hpp` |
| Recovery | `recovery_journal.*`, `autosave_controller.*` |
| Optional hardware/UI | `alsa_audio_backend.*`, `alsa_realtime_host.cpp`, `mixer_gui.cpp` |

## Data flow boundaries

- Project JSON and decoded media are loaded/prepared on a control or offline thread.
- The clip renderer produces track buffers offline; it allocates and is not a callback function.
- Realtime processors are configured before processing and use preallocated buffers and bounded parameter queues.
- The ALSA backend owns its worker thread and calls a supplied processing callback with preallocated input/output buffers.
- The recording session exposes a capture producer API backed by a bounded SPSC ring; a separate worker writes WAV data.
- The current ALSA host does not connect capture input to the recording session. A loaded project is also explicitly not live routing in that host.

## Realtime invariants

The audio callback path must not allocate, block on a mutex, log, access the filesystem, or access the network. SPSC queues require exactly one producer and one consumer. Any new graph or session publication mechanism must define object lifetime and destruction away from the callback. Overflow, queue rejection, device failure, and recording loss must be observable failures, not silent success.

## Persistence compatibility

The current canonical model is schema-v1. Media-source and clip arrays are additive optional schema-v1 metadata. Per-track bus membership is not present in the current `Track` model. Any future incompatible field must use an explicitly versioned schema migration with legacy fixtures and transactional rejection tests.

## Architecture gaps

The current tree does not yet contain separately integrated Sculptor, Observatory, and Archive applications. It lacks a full effects/plugin host, a complete MIDI device/editor pipeline, a project catalog/asset archive, and callback-to-recording wiring. See `FEATURE_MATRIX.md` and `INTEGRATION_PLAN.md`.
