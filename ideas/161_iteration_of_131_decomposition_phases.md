# 161 – Decomposition phases with cache-resident sub-problems

- **Parent:** 131
- **Date:** 2026-11-23

## Idea

From `DEC_FROM` (0.5) of the search on, for N ≥ `DEC_MIN_N` (400), the search runs only on sub-problems: a random
route and the routes nearest to it by the barycentre of their customers, up to `DEC_SIZE` (300) customers, form a
separate instance (route costs are independent) with its own renumbered matrix. The existing ruin and recreate
runs on it for `DEC_SLICE` (0.25 s), warm-started from those routes and at the temperature of the global
schedule, without fleet steps, resets or traces. `DEC_RET` 0: the sub-problem's best replaces the group if
cheaper; 1: its final current solution always replaces it (the threshold-accepting walk continues). The groups
overlap differently every phase. The `World` swap of 131 runs the search code unchanged on the sub-problem.

## Why

The "big bet" after ideas 158–160 found no lever: the R&R optima are locally optimal for every simple move, so a
gain must come from more search per second or a different intensification.
- The judge is memory-bound on the big tests (t24 at 0.44× of the M5, t06 which fits in the cache at 0.58×;
  matrix locality gave +30% on t24, 067). A 300-customer sub-matrix (720 KB) fits in L2.
- Decomposition phases are the standard tool of the best large-scale VRP heuristics (HGS-style decomposition,
  Santini et al.), as intensification, not as a fresh re-solve (131 used a fresh solve once).

## Expected effect

Locally (fixed work counts work, not time) at least neutral; on the judge 15–30% more work per second in the
second half of the search on N ≥ 400; −0.1 to −0.3% on the big tests.

## Implementation notes

`singletonCost`'s memo becomes the global `singleMemo` (swapped). `decPhase()` builds the sub-instance (ids
sorted to keep the 067 locality, K = n if K ≥ N else the group's routes plus the free fleet), computes `minIn`,
rebuilds the routes, runs `ruinAndRecreate` with `decDepth` > 0 and maps the result back. In the main loop the
phase runs at the `(iter & 15) == 0` check and `continue`s, so phases run back to back.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 161 (reverted in the next commit).
- **Results** (judge-level fixed work, seeds 41–44, paired with the base `a1768b8`; positive = worse):

  | Variant | t24 | u22a |
  |---|---:|---:|
  | `DEC_RET` 0 (best), size 300, slice 0.25 | +0.14% | +0.28% |
  | `DEC_RET` 1 (current) | +0.01% | +0.41% |
  | size 600, slice 0.5 | +0.16% | +0.22% |

  17–18 phases per run, 16–17 of them replace their group (`DEC_RET` 0). All outputs feasible.
- **Verdict:** failed (no judge probe: the quality loss at equal work is larger than the plausible speed gain,
  ≈ −0.1% for +15% work).
- **Lessons:** restricting the search to route groups costs more than it intensifies: the moves across the group
  boundaries matter, as in 131 (small groups gain nothing). Decomposition is not the missing piece of this
  search; the cache argument alone cannot pay for it.
