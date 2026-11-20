# 023 – Re-split move: concatenate neighbouring routes and split them optimally

- **Parent:** 022
- **Date:** 2026-11-20

## Idea

A new move in the ruin-and-recreate loop. With probability `RESPLIT_P` an iteration does, instead of a ruin
and a recreate: pick 2–3 neighbouring routes, concatenate their sequences into one tour (each route's own order
kept), cut that tour optimally into routes with the exact DP split of 021, and replace the picked routes with
the result. The SA acceptance test is the same as for a normal iteration (the move changes the cost by
`new routes − old routes`).

## Why

- 021/022: the exact split decides globally and optimally *which consecutive customers share a route*; as a
  start it gave t18 −2.5% and g21 −2.4%. The ruin-and-recreate decides route membership one customer at a time
  (greedy cheapest insertion), so moving a whole block across a route boundary, or rebalancing two or three
  routes at once, is hard for it.
- Concatenating existing routes keeps their good internal order (intra-route order is already near optimal,
  section 8), so — unlike the sweep tours of 021 — the tour is good, and the DP only chooses the boundaries: it
  can shift the boundary between two routes, merge two routes (fewer car-days), or split one into two where
  that pays (more routes are allowed when K = N or the K limit is not reached).
- Both concatenation orders (A then B, B then A) are tried; with 3 routes the 3 cyclic orders. Cheap: the DP
  over m customers costs O(m · L) incremental extensions (m ≈ 50–300).

## Expected effect

Screening at `SLOW=4`: t18 and g21 (K-limited) −0.5% or better; t24, g22, g23 not worse; small per-iteration
cost (re-split iterations should take at most a few ms).

## Implementation notes

- Reuse the 021 split code (`splitTour` and its incremental segment evaluation). Generalise it to split a given
  tour of m customers (a subset) with an optional maximum number of routes `maxR`; return the routes and the
  total cost, or "infeasible".
- Picking the routes: a random customer s; route A = `routeOf[s]`; the other routes = the first 1 or 2 distinct
  live routes among `routeOf[j]` for j in `nbr[s]` (geographic neighbours), uniform choice of 2 or 3 routes.
  If fewer exist, skip the move (do a normal iteration).
- Route limit: `maxR = (number of picked routes) + (K − live routes)` (with K = N effectively unlimited; cap
  at the number of picked routes + 2 to keep the DP small).
- Tours: all concatenation orders of the picked routes (2 for two routes, 3 cyclic ones for three); take the
  cheapest split. Each tour's split cost is exact (as in 021: optimal τ, all days).
- Applying the move: `touch()` the picked routes (so that undo works as now), replace their contents with the
  new routes (extra routes go to empty slots or new slots via the existing `openRoute` mechanism or an
  equivalent; fewer routes leave empty routes, removed on acceptance by `compact()`), update `routeOf`, then the
  usual acceptance test with `newCost = totalCost(cur)`.
- Macro `RESPLIT_P` (default 0.0 = current behaviour, decision-identical; the `RESPLIT_P > 0 &&` guard keeps the
  random stream). Debug output: number of re-split moves, how many were accepted / improved the best, and their
  mean time.
- Verification: a `CHECK_RESPLIT` build that rebuilds every new route with `rebuild()` and compares its total
  with the split's segment cost (abort on a difference > 1e-6 relative) and checks that every customer is in
  exactly one route afterwards.
- Screening (protocol of CONCEPT.md): `RESPLIT_P` 0 vs 0.05 vs 0.15, `SLOW=4`, seeds 171–185, tests t12, t18,
  t24, gen/g21_mixed_scattered_k.in, gen/g22_urban_many.in, gen/g23_rural_rare.in.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `f08c202` on the worktree branch `worktree-agent-a7cf13f8c46636fd2` (Opus implementer; never merged
  into main, so nothing to revert). No logged run.
- **Results:** default decision-identical (15/15 `cmp`); `CHECK_RESPLIT` (+ `CHECK_SPLIT`) no abort on t12, t18,
  t24, g22, outputs feasible. Implementation choices: no segment length limit inside the re-split (the current
  cuts are always a candidate), the move is applied only if strictly cheaper, a draw with too few neighbouring
  routes falls back to a normal iteration.

  Screening (`SLOW=4`, seeds 171–185), paired change vs `RESPLIT_P=0` ± se (t), iteration ratio:

| Test | `RESPLIT_P=0.05` | `RESPLIT_P=0.15` |
|---|---|---|
| t12 | +1.08 ± 0.49 (+2.2) ×0.66 | +0.88 ± 0.42 (+2.1) ×0.36 |
| t18 | +0.73 ± 0.49 (+1.5) ×0.71 | +1.49 ± 0.56 (+2.6) ×0.46 |
| t24 | +0.37 ± 0.68 (+0.5) ×0.79 | +1.49 ± 0.47 (+3.1) ×0.61 |
| g21 | +1.10 ± 0.35 (+3.2) ×0.75 | +1.91 ± 0.21 (+9.0) ×0.53 |
| g22 | +1.11 ± 0.41 (+2.7) ×0.49 | +4.06 ± 0.48 (+8.5) ×0.28 |
| g23 | +0.52 ± 0.83 (+0.6) ×0.68 | +1.56 ± 0.97 (+1.6) ×0.43 |

  Debug (seed 171, P = 0.15): only 1–5% of the re-splits found a cheaper cut (t12 52 of 1500, t18 32/1068, t24
  17/524, g21 14/687, g22 5/142, g23 30/415); a re-split costs 0.9–2.1 ms on the local tests and 12.9 ms on g22,
  6–20× a normal iteration; 30–41% of the 3-route draws on t18/g23 found too few distinct neighbouring routes.

- **Verdict:** failed (worse on every test, t up to +9; dropped after the screening).
- **Lessons:**
  - Ruin and recreate already keeps the route boundaries (and merges) of neighbouring routes near optimal for
    their concatenated order: the exact split almost never finds a better cut. The split's value was as a
    *start* when K binds (022), not as a move.
  - Expensive exact moves need a high success rate; at 1–5% they only cost iterations.
