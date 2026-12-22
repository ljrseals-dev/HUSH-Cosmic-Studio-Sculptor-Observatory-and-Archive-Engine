# Provisional Tempo and Automation Persistence

## Status — blocked from merge

The current branch contains a provisional implementation, but it must not be merged as schema-v1. Older HUSH readers can ignore unknown top-level arrays and then drop them on save. A schema-v2 migration is required; see [SCHEMA_MIGRATION_BLOCKER.md](PR_RECOVERY/SCHEMA_MIGRATION_BLOCKER.md).

## Provisional data model

The current experiment adds two arrays:

- `tempo_map`: ordered beat/BPM points. When absent or empty, the project uses the implicit default of 120 BPM at beat zero.
- `automation_lanes`: stable lane ID, non-empty target string, interpolation (`step` or `linear`), and ordered beat/value points.

This experiment currently keeps schema_version 1, which is not accepted as a safe compatibility contract. The final implementation must move these fields into schema-v2 (or provide unknown-field preservation) while retaining v1 read support.

## Validation

Tempo points must be finite, start at beat zero, use strictly increasing non-negative beat positions, and have BPM in [1, 1000].

Automation lane IDs must be non-empty and unique; targets must be non-empty; interpolation must be one of the supported values; each lane must contain at least one point. Point beats must be finite, non-negative and strictly increasing; point values must be finite.

The parser requires complete numeric-token consumption. Inputs such as `120.5.6` or `0.5.7` are rejected instead of partially parsed. JSON string escaping is decoded using the same project parser path as other persisted IDs and targets.

## Serialization

Double-precision beat and BPM values are emitted with `max_digits10` precision to preserve round-trip equality. Automation values retain float round-trip precision.

## Explicit limits

This is persistence only. It does not implement:
- sample-accurate automation playback;
- read/touch/latch/write modes;
- automation recording;
- target parameter binding or delivery to the realtime engine;
- GUI lane editing or curve manipulation.

Do not claim those capabilities from the presence of serialized curves.
