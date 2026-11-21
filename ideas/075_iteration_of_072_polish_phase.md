# 075 – Polish phase: systematic single-customer relocation at the end

- **Parent:** 072
- **Date:** 2026-11-21

## Idea

From `POLISH_AT` of the search time on, restart from the best solution and relocate the customers one by one in
a fixed random order (remove, best reinsertion, keep only improvements), cycling until the time ends.

## Why

A full pass over N customers costs about as much as 70 normal iterations; the low-temperature SA end, with
random ruins of 1–40 customers, may leave single-customer improvements.

## Expected effect

A small, safe gain at the end of every run.

## Implementation notes

`POLISH_AT` ≥ 1 is decision-identical. Runs are identical to the base until the polish starts, so the paired
differences have very low variance.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cbd1c3f`, reverted in `6a37ab8`.
- **Results:** pooled vs `sr25` (seeds 16–25, judge level): from 95% −0.02% (se 0.01, t −3.7), 90% +0.02%
  (t 2.8), 80% +0.15% (t 12.1).
- **Verdict:** failed (real but negligible).
- **Lessons:** the SA end is already a local optimum for single relocations; the last 20% of SA is worth more
  than any polishing. The gap to the leader is in the grouping (basin), not in local optimality.
