# 079 – Prefix-sum lateness evaluation

- **Parent:** 071
- **Date:** 2026-11-21

## Idea

A delay δ entering stop k of a day shrinks by each stop's waiting time. So stop j ≥ k starts
max(0, X − pw[j]) later, with pw = prefix sum of the waiting times and X = δ + pw[k − 1]. Its lateness grows by
W[j] · max(0, X − lkey[j]), with lkey[j] = pw[j] + max(0, B[j] − st[j]). With next-smaller-lkey pointers, the
sum skips the stops that do not get late and stops once pw[j] ≥ X. The return time comes from the slot's time
map (`sufA`, `sufB`). This exact computation replaces the delay propagation loops in `fastSlot`, `laterSlotCost`
and `lateIncrease`.

## Why

The work counters at judge level show 15.6 propagation steps per fast slot on g22 and 10.8 on t24. Propagation
is the largest work share on g22 (36%); the g22 profile has `fastSlot` at 38%, mostly in that loop, and
`lateIncrease` at 12%.

## Expected effect

Decision-identical; g22 / t24 propagation steps −50% or more, time −10% or better.

## Implementation notes

`simulateDay` fills `pw`, `lkey` (int, clamped at 2^30) and `nxs` (monotonic stack). An earlier arrival
(possible without the triangle inequality for travel times) falls back to the loop.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `0664b09` (code, `LATE_FAST` 0 = off), reverted in `6a0c397`.
- **Results:**
  - Output identical to the release candidate on 8 tests (FIXED_ITERS 3000); `CHECK_REBUILD`, `CHECK_FAST`
    and `CHECK_PRUNE` pass.
  - g22 propagation steps only −17% (256M → 211M).
  - Time (EVAL build, FIXED_ITERS 8000, best of 3): g22 2.12 → 2.56 s, t24 1.66 → 2.14, g20 1.60 → 1.96,
    g21 0.98 → 1.22, g19 0.82 → 1.08, t18 0.51 → 0.60.
  - With `LATE_FAST` 0 (arrays filled but not used) g22 is already at 2.52 s.
- **Verdict:** failed (+20–30% time).
- **Lessons:**
  - On g22 the delay mostly runs through stops that are already late. Each of those contributes to the sum, so
    skipping the punctual ones saves little.
  - Three more per-stop arrays in `simulateDay` cost ~20% on their own: the incremental arrays are close to
    the memory budget, and any new per-stop data must pay for itself many times over.
  - A bulk sum over runs of late stops would need a range-max structure per day: too heavy to maintain.
