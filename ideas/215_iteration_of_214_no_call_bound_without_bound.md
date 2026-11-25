# 215 – No call bound where there is no bound yet

- **Parent:** 214 (the bound of the whole call is 179)
- **Date:** 2026-11-25

## Idea

`callExcluded` is skipped for the first candidate route of a reinsertion (no bound yet, a neighbour is known): it can only exclude
an infeasible route there. The scans of all routes (no candidate was feasible) keep it.

## Why

Counted in 214: 8–44 of the slot visits of a reinsertion happen in the bound of the first route.

## Expected effect

Identical decisions, 1% less time (a first timing on 8 instances gave x0.990 before this file was written), about +0.01 points.

## Implementation notes

One condition in `bestInsertImpl`. The `WORK` counts change, so identity is checked with `FIXED_ITERS`.

**Rule (fixed in advance):** outputs byte-identical at `FIXED_ITERS` 8000 on 8 instances and at `FIXED_ITERS` 500 on all dev instances
(seed 5); `CHECK_PRUNE` clean on 10; time at most 0.995 (the timing above counts); fuzz of 20 new instances: none invalid that the
release `504368b` solves. Submissions together with 214, on the user's word.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Status:** in progress
