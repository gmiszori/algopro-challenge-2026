# 120 – Temperature on the grouped type

- **Parent:** 065
- **Date:** 2026-11-21

## Idea

`TEMP_FACTOR` and `TEMP_END` were tuned on the old suite; check them on the grouped (test-19) instances, where
the basin is set in the hot phase.

## Why

See 119: the structure before the fleet minimisation decides the result on the grouped type.

## Expected effect

A better basin on the grouped type.

## Implementation notes

Compile-time values only.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** fixed-work, test-19 set, seeds 16–23: `TEMP_FACTOR` 8 −0.12% (t −0.5), 40 +0.18%;
  `TEMP_END` 1e-4 +0.38% (t 1.6).
- **Verdict:** failed.
- **Lessons:** the SA parameters are at a flat optimum on this type too.
