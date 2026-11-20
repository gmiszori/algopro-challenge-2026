# 021 – Giant tour + optimal split as the start solution

- **Parent:** 016 (independent of 018–020)
- **Date:** 2026-11-20

## Idea

A completely different construction ("route-first, cluster-second", Prins 2004): order **all** customers in
one giant tour, then cut the tour into consecutive segments (= routes, sequence order kept) with a dynamic
program that finds the **optimal** cut for that order, using the exact multi-day route cost. Several giant
tours are tried; the best split solution competes with the current cheapest-insertion starts, and the cheaper
one goes into ruin and recreate.

## Why

- The current start is greedy cheapest insertion (one customer at a time). The big tests run only 3–16k
  ruin-and-recreate iterations at judge speed (017), so the start may still matter there; 011 only tested
  the construction *time*, not a different kind of start.
- The split decides *which customers share a route* globally and optimally for the given order, which is
  exactly the gap named in section 8. It also handles both K regimes exactly (route-count dimension).
- Feasibility of a segment is monotone: a route is feasible iff on every day the duration without waiting
  is ≤ M and the load stays ≤ C (τ can always be moved later; see section 8, idea 001). Appending a customer
  never makes an infeasible segment feasible, so each start index extends only until the segment breaks.

## Expected effect

Start cost (before R&R) on t18, t24, g22, g23 lower than the best insertion start; final cost at `SLOW=4`
−1% or better on at least t24/g22/g23, neutral on t06/t12 (which converge anyway).

## Implementation notes

- Keep the coordinates (x, y) in `readInput()` (now read and discarded) — needed for the angle order.
- **Giant tours** (each one a permutation of 1..N):
  1. angle sweep: customers sorted by `atan2(y, x)` around the depot, ties by distance from the depot; one
     tour per start angle (8 start angles: rotate the sorted list so that it starts at angle k·45°);
  2. nearest-neighbour tour on `d` starting at the customer nearest to the depot, then improved with a
     cheap 2-opt (asymmetric d: evaluate reversals with the real d both ways; cap the time).
  Optionally also both directions of each tour (asymmetric distances, windows).
- **Segment cost** `cost(i, j)` = exact cost of the route made of tour positions i+1..j in tour order (all
  days, optimal τ, as `routeCost()` / `rebuild()` compute it; INF if infeasible). For each start i extend j
  one by one, incrementally: per day keep the last stop, the departure time at the current τ, distance, load,
  max load, lateness, the no-wait duration and the return-time map (α, β) (see `GRoute` comments). Appending c
  touches only c's days, O(1) per day. τ = max(T, max_q(β_q − M)); when τ increases, re-simulate the days
  of the segment at the new τ (O(segment size)). Stop extending at the first infeasible j (monotone). Cap
  the segment length at `SPLIT_MAXLEN` (default 250) customers. Verify the incremental cost against
  `routeCost()` in a `CHECK_SPLIT` build (abort on a difference > 1e-6 relative).
- **DP**: K ≥ N (no effective route limit): `V[j] = min_i V[i] + cost(i, j)`; K < N: `V[k][j]` with the number of
  routes (k ≤ K), take the best over k ≤ K. Back-track the cuts, build the routes, `rebuild()` each.
- **Integration** in `solve()`: macro `SPLIT_START` (0 = off, current behaviour, decision-identical — check
  with the `FIXED_ITERS=3000` `cmp` test of 016; 1 = run the split starts first, then the insertion
  multi-start in the remaining construction time, and take the cheapest solution of all as the R&R start).
  Report in the debug output the best split cost, the best insertion cost and the time the split took.
- Time: the split must fit in the construction budget (CONSTRUCT_END = 1.0 scaled s; at `SLOW=4` that is
  0.25 s real). If it is slower on big N, measure and report it; limit the number of giant tours to what fits.
- **Screening**: base vs `SPLIT_START=1`, tests t06, t12, t18, t24, gen/g22_urban_many.in,
  gen/g23_rural_rare.in, seeds 86–93 (8 seeds), `SLOW=4` and `SLOW=1`; report start costs, final costs
  (`python3 tools/score.py`), iterations.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
