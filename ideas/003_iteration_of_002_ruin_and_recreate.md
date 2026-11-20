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

- **Commit:** `ac89e08` (results/log.csv, idea 003, 2026-11-20). **Judge: 80.40 / 100** (002: 41.23), 1st place
  on the leaderboard at submission time.
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.68 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,556,874.01 | 0.9723 | 0.919209 | 8.52 |
| t12 | 26,379,296.53 | 0.9250 | 0.791370 | 8.52 |
| t18 | 78,574,499.84 | 0.8947 | 0.716178 | 8.52 |
| t24 | 233,933,066.04 | 0.8977 | 0.723408 | 8.52 |

  Sum of the 5 local scores: 4.1192 (002: 2.1967).

  Cost breakdown (checker): t06 base 17.1M + km 17.3M + lateness 0.19M, 8 cars/day; t12 base 10.8M + km 15.1M
  + lateness 0.43M, 6.1 cars/day; t18 base 35.4M + km 42.5M + lateness 0.68M, 12.8 cars/day; t24 base 112.7M
  + km 120.2M + lateness 1.0M, 30 cars/day.

  Iterations in 7.5 s (one run): t04 582k, t06 20k, t12 18k, t18 22k, t24 4.8k (t24 was still improving
  about every 4th iteration at the end).

  Temperature factor (one run each, 3 tests run in parallel): 0.0005 → t12 26.29M, t18 77.47M, t24 234.0M;
  0.002 → 25.88M, 77.80M, 230.4M; 0.008 → 25.97M, 80.87M, 238.3M. 0.002 kept.

- **Verdict:** worked. Predictions: t24 −20% ✓ (−56%), G/X ≥ 0.5 ✓ (0.90); t18 ≥ 0.65 ✓ (0.89); t12 ≥ 0.8 ✓
  (0.92); t06 ≥ 0.95 ✓ (0.97); local sum ≥ 3.0 ✓ (4.12).
- **Lessons:**
  - Ruin and recreate is the method: lateness almost vanished (t24 131M → 1.0M), km halved, fewer cars/day
    (t24 38 → 30, t18 15 → 12.8).
  - Remaining cost is about half fixed fees, half km over the allowance.
  - Run-to-run noise is large on the big tests (t18 with the same parameters: 74.2M, 77.8M, 78.6M → ±3%).
    Comparisons of later ideas need several runs or seeds, not one.
  - t24 is far from converged (4.8k iterations, still improving often) → iteration speed is the next lever
    for the big tests (hidden groups 4–5 have N up to 1500).
  - The temperature factor matters less than the noise between 0.0005 and 0.002; 0.008 is clearly worse.
