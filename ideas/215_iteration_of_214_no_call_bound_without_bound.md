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

- **Commit:** `33728ac`.
- **Results:** time x0.990 against 214 (8 instances, 0.986 to 0.995, all outputs identical); `FIXED_ITERS` 500: 87 of 87 identical with
  `504368b`; `CHECK_*` 20 of 20 clean. Fuzz (seeds 21500–21519): 19 of 20 valid, longest 9.95 s; the invalid one (f21502, N 416,
  K 10) is also invalid with `504368b` (3 of 3 runs): rule passed. With 214: local time about x0.848 against the release.
- **Judge:** five submissions of `33728ac` (214 + 215): 91.45, 91.09, 91.52, 90.67, 91.28: mean 91.202, sd 0.341, se 0.152. Against 210 (91.024, se 0.076, the same search without the speed-up): +0.178 (t 1.0); against 193 (91.151, se 0.085): +0.051 (t 0.3). The sign is right, not distinguishable.
- **Verdict:** worked (exact), submitted with 214 (user, 2026-11-25).
- **Lessons:** none beyond 214.
