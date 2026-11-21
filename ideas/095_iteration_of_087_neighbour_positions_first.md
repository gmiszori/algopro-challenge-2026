# 095 – Neighbour positions first in the insertion scan

- **Parent:** 087 (and 010)
- **Date:** 2026-11-21

## Idea

`bestInsertImpl` scans the positions of a route in order, so its pruning bound is only as tight as the best
position found so far. A first pass now evaluates only the positions next to one of c's `PF_NBR` nearest
neighbours. A second pass then scans the other positions with the tight bound. The slot caches carry over
between the passes. Ties go to the smaller position, so the result equals one ordered scan.

## Why

On r22 the insertion search takes 83% of the run, mostly slot evaluations with their delay propagation
(1.7G propagation steps).

## Expected effect

Exact; fewer slot evaluations for the customers on many days.

## Implementation notes

- Only for customers with at least `PF_ND` (10) days, in routes with at least `PF_MIN` (8) customers, and once
  the neighbour lists exist.
- In two-pass mode the pruning tolerance is scaled by the route cost. With the absolute 1e-9, an equally good
  earlier position at a cost change of 0 was pruned by the rounding of the running bound.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commits:** code `90eaf5e` (off by default). Judge probes at 8000 iterations: reference `956bca9`, two-pass
  `3130929` (`results/judge/`). All three reverted (`f0b87c4`, `8fc765c`, `a955fbb`).
- **Results:**
  - Decision-identical on 6 tests (`PF_NBR` 8, `PF_ND` 10).
  - CHECK_PRUNE: one −0 vs −0 near-tie at the route-level bound on t24.
  - Slot evaluations −15 to −20%.
  - Local time, 6000 iterations: r22 −4%, t24 −6%, r19 −7%, t18 −3%.
  - Judge probe: same score (90.15), but the total time of tests 6–25 rose by 2.8% (25.07 → 25.76 s); per test
    −10% to +22%.
- **Verdict:** failed.
- **Lessons:**
  - The saved slot evaluations are cheap ones (the pruning already stops them early).
  - The second scan of the position loop costs as much as it saves, and more on the judge.
