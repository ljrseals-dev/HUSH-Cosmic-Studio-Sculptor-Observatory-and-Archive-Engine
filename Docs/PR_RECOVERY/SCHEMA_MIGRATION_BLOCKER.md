# Persisted Project Schema Migration Blocker

## Status

<badge color="warning">BLOCKS MERGE</badge>

The current project reader is intentionally strict for known object shapes but does not preserve arbitrary unknown top-level fields. Adding new persisted fields without a schema transition can cause older application versions to load a project and then save it without preserving the new data.

The current branch contains a provisional tempo/automation persistence implementation for review. It is not approved for merge as schema-v1.

## Affected pull requests

- #62: adds `tempo_map` and `automation_lanes` while retaining schema-v1.
- #70: adds `Track::bus_id` as a schema-v2 field; its renderer currently rejects schema-v2 projects despite its test using schema_version 2.
- #94: adds `Track::bus_id`, bus controls and inserts while retaining schema-v1.
- #95: uses explicit runtime track-to-bus mapping and does not persist assignments; this can remain a runtime-only API but must align with the eventual project model.

## Required design

Before accepting any new persisted routing, automation or insert fields:

1. Define schema-v2 as the version for new persisted semantics.
2. Preserve schema-v1 read support and its existing round-trip behavior.
3. Define whether newly created projects default to v2 or are upgraded only when a v2 feature is used.
4. Define explicit upgrade behavior for loaded v1 projects.
5. Reject v2-only fields in v1 documents with a typed error; do not silently ignore them.
6. Ensure a v2 reader/writer preserves every v2 field through load/save round trips.
7. Add v1 fixtures proving old files remain readable and unchanged when saved without upgrade.
8. Add v2 fixtures covering track bus IDs, tempo maps, automation lanes, bus controls and inserts as those models are accepted.
9. Document what older application versions do when they encounter v2 projects (fail closed, never silently drop fields).

## Specific model questions

- Should `Track::bus_id` be required or optional in v2?
- What is the default routing for an empty bus ID: named capture bus if present, otherwise first configured bus, or must every v2 track specify an ID?
- Are tempo-map points required to start at beat zero, and what BPM bounds are product policy?
- What automation target namespaces are valid (track, bus, plugin/insert parameter)?
- Are bus inserts ordered processor records with stable IDs and versioned parameter state?
- Which fields are v2-only and which are genuinely additive metadata?

## Do not merge yet

The core CI result on the provisional branch does not remove this compatibility blocker. Keep the code/tests available for review, but do not merge PR #108 until the schema contract and tests are revised.
