# Host Final-Save Lifecycle Contract

`finalize_dirty_project()` is a non-audio shutdown helper. It is intentionally separate from the Qt window and ALSA host so the final-save ordering and failure semantics can be tested without starting a device.

## Contract

1. If the project is not dirty, return `NotRequired` and invoke neither writer.
2. If the project is dirty, require a project-file writer.
3. Write the canonical project file first.
4. If the project writer returns failure or throws, report `ProjectWriteFailed` through `AutosaveController` and do not append a recovery snapshot.
5. Only after the canonical project file succeeds, append the recovery snapshot.
6. If journal append fails, return `Failed` even though the project file may already have been written; do not claim the two writes were atomic.
7. Return `Saved` only when both operations succeed.

The helper must run on a GUI/main or shutdown thread after the audio callback has stopped. It must never run in the audio callback.

## Test coverage

`hush_host_final_save_tests` covers clean shutdown, missing writer, throwing writer, project-file failure preventing journal append, journal failure after successful project write, and complete success.

## Remaining limitation

The helper and its contract test do not prove that every GUI/ALSA shutdown path calls it. Application lifecycle wiring and shutdown ordering remain a separate integration gate. Power-loss durability is not claimed.
