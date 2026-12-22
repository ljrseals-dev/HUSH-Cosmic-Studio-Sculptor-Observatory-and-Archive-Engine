# HUSH Cosmic Studio feature matrix

Statuses describe source presence, not release qualification. `IMPLEMENTED` means a source implementation exists; it does not imply complete product behavior.

| Feature | Status | Evidence / boundary |
|---|---|---|
| C++20 core build | IMPLEMENTED | `hush_core` in CMake |
| Schema-v1 project JSON | IMPLEMENTED | `project.*`, contract tests |
| Media-source and clip metadata | IMPLEMENTED | Optional schema-v1 arrays; sample-frame positions |
| Offline clip-to-track rendering | IMPLEMENTED | `clip_renderer.*`; allocation/offline only |
| Bus graph validation/rendering | IMPLEMENTED | `bus_graph.*`, `bus_renderer.*` |
| Realtime bus engine/host | IMPLEMENTED | Preallocated processing and graph publication foundations |
| Track-to-bus realtime router | IMPLEMENTED | Separate runtime stage; full project/GUI/ALSA composition remains open |
| Qt mixer shell | PARTIAL | Optional Qt Widgets executable; not a full studio workspace |
| ALSA host | PARTIAL | Optional explicit host; no hardware qualification |
| Recording capture ring | IMPLEMENTED | Bounded SPSC; overflow counter |
| Streaming float-WAV writer | IMPLEMENTED | Worker-side RIFF/WAVE writer; RF64 absent |
| Recording session | PARTIAL | Single interleaved stream and worker; no per-track capture integration |
| Transactional take identity | IMPLEMENTED | Staged clips can receive a shared project-scoped take ID |
| Take playlists/comping/punch | NOT IMPLEMENTED | No complete persisted workflow |
| Transport/tempo/automation foundations | PARTIAL | Core exists; GUI and live parameter application incomplete |
| MIDI learn/MPE foundations | PARTIAL | No complete device I/O/editor/record/playback pipeline |
| Built-in effects | NOT IMPLEMENTED | No completed insert-effect chain |
| Third-party plugin hosting | NOT IMPLEMENTED | No supported plugin format claimed |
| Observatory performance dashboard | NOT IMPLEMENTED | Backend counters exist; complete bounded metrics/reporting subsystem absent |
| Archive catalog/manifest/restore | NOT IMPLEMENTED | Recovery journal is not a project archive/catalog |
| Offline-first privacy contract | IMPLEMENTED | Contract and source denylist; runtime network observation NOT RUN |
| Hardware audio qualification | NOT RUN | No named-device acceptance evidence in this baseline |
| Release qualification | NOT RUN | Required hardware, performance, and privacy gates remain open |

## Status vocabulary

- **IMPLEMENTED** — source implementation exists.
- **PARTIAL** — a foundation exists but the complete user-visible workflow or integration is missing.
- **NOT IMPLEMENTED** — no implementation is present in the inspected source baseline.
- **NOT RUN** — the required validation was not executed or no evidence is attached.
- **BLOCKED** — a named dependency prevents execution.
