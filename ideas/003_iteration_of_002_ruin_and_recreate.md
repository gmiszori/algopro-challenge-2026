# 003 – Ruin and recreate with simulated annealing

- **Parent:** 002
- **Date:** 2026-11-20

## Idea

Keep the 002 construction, but only for about the first second (multi-start, keep the best). Spend the rest of
the time (until ~8.5 s) improving that solution with **ruin and recreate** (large neighbourhood search):

1. **Ruin:** remove k customers (k uniform in [1, min(N, 20)]) with one of these operators:
   - *related* (40%): a random seed customer and its nearest neighbours (by `d[i][j] + d[j][i]`), each taken
     with probability 0.7 while walking the neighbour list;
   - *string* (25%): a contiguous segment around a seed in its route, and segments around the seed's nearest
     neighbours in up to 2 other routes;
   - *random* (15%): k random customers;
   - *route* (20%): all customers of a random route (if it has at most 40), to let the search close routes and
     save the fixed fee.
2. **Recreate:** reinsert the removed customers one by one (random order, or by number of active days, hardest
   first) with the 002 cheapest insertion (exact τ, real per-day cost), and allow opening a new route when that
   is cheaper and fewer than K routes exist. To keep it fast, only the routes of the customer's 20 nearest
   neighbours (plus empty routes) are scanned; if none of them is feasible, all routes are scanned.
3. **Accept** with simulated annealing: accept if `new < cur − Temp · ln(u)`. Temp falls exponentially (by
   elapsed time) from `T0 = 0.002 · cost_start / N` to `T0 / 1000` at the end. The factor 0.002 was picked from
   {0.0005, 0.002, 0.008} on t12/t18/t24 (see Evaluation). Keep the best
   solution seen.

Changed routes are backed up before modification and restored if the move is rejected.

## Why

002 showed that the greedy construction leaves a lot on the table: km over the allowance and lateness dominate
(t24: km 258M + lateness 131M vs fees 145M), and different construction orders differ by 5–15%. Ruin and
recreate (as in SISR, Christiaens & Vanden Berghe 2020) is the standard strong method for rich VRPs, it reuses
the exact insertion evaluator we already have, and a single iteration only touches a few routes, so many
thousands of iterations fit in 8 s.

## Expected effect

- All tests feasible, runtime ≤ 9 s.
- t24 cost −20% or more (G/X 0.39 → ≥ 0.5), t18 G/X 0.53 → ≥ 0.65, t12 0.68 → ≥ 0.8, t06 0.89 → ≥ 0.95.
- Local sum 2.20 → ≥ 3.0.

## Implementation notes

- Neighbour lists: for each customer the 40 nearest by `d[i][j] + d[j][i]` (partial sort, O(N² log 40)).
- `routeOf[c]` maps a customer to its route index; maintained by every move and rebuilt after compaction.
- Empty routes stay in the vector during an iteration (cost 0) and are removed only when a move is accepted.
- The insertion scan is the 002 code, factored into a function `bestInsertInRoute(route, c, bound)` with a
  pruning bound; construction uses it too, so 002 behaviour is unchanged.
- Removing customers never breaks feasibility (triangle inequality; every load can only decrease).
- Risk: the temperature scale (`TEMP_FACTOR`, overridable with `-DTEMP_FACTOR=` for experiments).
- Construction runs until 1.0 s (or until the first feasible solution), the search until 8.5 s.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:**
- **Lessons:**
