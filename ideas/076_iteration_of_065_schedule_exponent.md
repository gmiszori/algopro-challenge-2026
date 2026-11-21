# 076 – Shape of the cooling schedule

- **Parent:** 065
- **Date:** 2026-11-21

## Idea

temperature = temp0 · (tempEnd / temp0)^(frac^`TEMP_POW`): > 1 stays hot longer, < 1 cools faster.

## Why

The basin is fixed by 20–25% of the search (065); a hotter middle phase might choose better groupings.

## Expected effect

Fewer bad basins at the same compute.

## Implementation notes

`TEMP_POW` 1 is decision-identical. Screen at judge level vs `sr25`, seeds 16–25.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cbd1c3f`, reverted in `6a37ab8`.
- **Results:** pooled: 1.5 −0.03%, 2.0 +0.04%, 0.7 +0.22% (t 2.2). Also with the 072 mix: `TEMP_FACTOR` 12
  +0.14%, 27 +0.05%.
- **Verdict:** failed (neutral).
- **Lessons:** the exponential schedule from `TEMP_FACTOR` 18 is at a flat optimum.
