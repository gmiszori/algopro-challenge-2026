# 105 – Reset to the best solution late in the search

- **Parent:** 093
- **Date:** 2026-11-21

## Idea

At search fractions `RESET_A` and `RESET_B` (not during a fleet trial) the current solution goes back to the best
one found so far, if it is worse.

## Why

Judge-level seeds of t06, r17, r21 and r22 end 0.8–2.5% apart. The SA walk may drift away from a good basin late
in the search; restarting it from the best concentrates the remaining time there.

## Expected effect

Smaller seed spread and −0.1% pooled on the realistic suite.

## Implementation notes

Static schedule inside the `ruinAndRecreate` loop; `cur` rebuilt from `bestOut`, `compact()`, cost recomputed.
`RESET_A` = 2 (never) is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (screened from a working-tree build; the patch is the `ruinAndRecreate` block described above).
- **Results:** fixed-work, realistic suite, seeds 16–35 against the release candidate (`db8e15b`):
  `RESET` 0.6+0.8 −0.03% (t −1.2), 0.8 −0.03% (t −1.4), 0.5 −0.00% (cur is already at the best almost always).
- **Verdict:** failed (neutral).
- **Lessons:** at `TEMP_FACTOR` 18 the SA stays at or next to its best; the seed spread is between basins
  reached early, not drift late in the search.
