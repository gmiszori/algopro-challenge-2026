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
