# 233 – Diagnostic: swap / 2-opt* in mid-search states; what drives the seed spread on t24

- **Parent:** 232 (second speed / method bet), 038 (polish of final solutions only)
- **Date:** 2026-11-26

## Idea

(1) If classical inter-route moves (swap, 2-opt* tail exchange, granular by `NBR`) find improvements in states that are not yet converged,
a local-search phase inside the ruin and recreate could make the search more efficient (the method of the strongest large-scale VRP
solvers). 038 measured them only on final solutions. (2) The judge spread on test 24 is large (101 draws: 206.6–225.0M, median 213.5M,
new target 200M); if one route more or less explains it, a fleet mechanism could cut it.

## Why

The leaders are beyond our 30× compute on t24 (144: −3.1%; target −5.7%), and 232 showed that the insertion is not slow per call.

## Expected effect

Diagnosis: the polish gain per state, and the correlation of the final route count with the cost.

## Implementation notes

`build/x232/pol.cpp` (copy of the release): with `INIT` and `POLISH`, first-improvement swap and two 2-opt* variants of every customer
with its `NBR` neighbours in other routes, exact by `rebuild`, until no improvement. States: the release's final solutions at 1/4, 1/2
and full judge-level work (seed 4) on t24, k16a, k20a, k22a. Route counts: 12 seeds (101–112) of t24 at full fixed work.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (diagnostic copy, not in `src/`).
- **Results:**
  - Polish (12 states): t24 −0.0045% / −0.090% / −0.017% (1/4, 1/2, full work), k16a −0.007 / −0.001 / −0.022%, k22a −0.001 / −0.001 /
    −0.006%, k20a 0 / 0 / 0; 0.7–4 s per state. Even after a quarter of the compute the solutions are local optima for swap and 2-opt*.
  - t24 seeds 101–112 at full work: 208.3–213.5M (spread 2.5%); routes 26–29 with no relation to the cost (the four best have 28
    routes, the 28-route runs span 208.3–213.5M).
- **Verdict:** failed (diagnosis): no local-search phase to add, and the spread is not the route count.
- **Lessons:** with 232: the insertion is cheap per call, the solutions are local optima for the classical moves at every stage, and the
  spread comes from the basin, not from the fleet size. No speed or move-set lever is left that a rewrite in the last days could
  exploit; the remaining gap to the leaders is a different search, whose nature we cannot see.
