# 013 – Regret insertion in the recreate step

- **Parent:** 010 (current code `d531ba5` with GRAN 0 = the 010 behaviour, plus `SLOW` emulation)
- **Date:** 2026-11-20

## Idea

The recreate step reinserts the removed customers one by one in a fixed order (50% random shuffle, 50% by
number of active days, descending), each into its cheapest position. Add a **regret-2 recreate**: always
insert next the pending customer whose second-best option is the most expensive compared with its best
option (`regret = best2 − best1`), i.e. the customer that loses most if it waits. Use it in a fraction
`REGRET_P` of the iterations instead of the current orders.

## Why

- 012 and its follow-up screening showed that at judge speed (`SLOW=4`) quality per iteration matters more
  than the iteration count: RUIN_MAX 40 beats 20 and 10 although those give ×1.6–2.4 iterations; granular
  insertion (×1.45 iterations, cruder choices) lost 1.7% on t24. The temperature is flat. So the lever is
  better recreate decisions.
- Sequential greedy insertion in a random order often blocks the good slot of a customer that has only one
  good route (tight time window, duration-bound route-days, capacity) by an easy customer that could go
  anywhere. Regret insertion is the classic remedy (Ropke & Pisinger's ALNS: the regret heuristics are the
  strongest insertion operators for VRPTW-like problems). Our routes are duration-bound on many days (t24:
  5–23 binding days per route) and t12/t18 are capacity/fleet-limited (K = 11/22), exactly where order
  matters.
- Cost: the first evaluation of all pending customers is about what we do today (with weaker pruning); after
  each insertion only the changed route is re-evaluated for the pending customers that have it as a
  candidate: ~k²/2 single-route evaluations for k removed customers. Expect 1.5–2.5× the time per regret
  iteration.

## Expected effect

- Iterations per second fall (×0.5–0.7 at `REGRET_P = 1`), but the seed-mean cost improves: at `SLOW=4` the
  score sum (t06, t12, t18, t24) +0.03 or more for some `REGRET_P`; t12 and t18 gain most.
- At `SLOW=1` no test's mean cost more than 1% worse.

## Implementation notes

1. **Refactor `reinsert(c)`** (no behaviour change) into helpers that the regret code reuses:
   - `candRoutes(c, cand)`: the candidate route list as today (routes of `nbr[c]`, distinct, live, at most
     `CAND_ROUTES`, in neighbour order);
   - `openRoute(c)`: put c into a new singleton route (empty slot or `push_back`, `touch`, `routeOf`) as today;
   - `insertAt(c, ri, pos)`: `touch(ri)`, insert into `seq`, `rebuild`, `routeOf[c] = ri`.
   `reinsert(c)` uses them and must stay decision-identical: check with `-DFIXED_ITERS=3000`, seeds 1–3, t06,
   t12, t18, t24 against `build/v013base` (the current code with the same flag): identical costs. Commit
   (`refactor: insertion helpers for the recreate step`).
2. **Regret recreate** `regretRecreate(removed)` (returns false if a customer fits nowhere, like `reinsert`):
   - Pending customers u = the removed list. Per pending customer a row of entries
     `{ri, val, pos, state}` with state EXACT (val is the exact best delta in route ri, pos valid) or
     PRUNED (the result was "nothing below the bound": the true value is ≥ the bound used, or infeasible),
     plus `newCost[u]` = total cost of the singleton route {c} if `liveRoutes() < K` (INF otherwise).
   - **Row computation** for c: entries for `candRoutes(c)` (skip empty routes), scanned in that order with
     `bound = second-best value so far` among the row's EXACT values and `newCost` (INF while fewer than two
     values exist): `bestInsertInRoute(cur[ri], c, bound, pos)`; a result `< bound` is EXACT, otherwise
     PRUNED.
   - `best1(u)`, `best2(u)` = the two smallest among the EXACT values and `newCost[u]`.
   - **Loop** while pending customers remain:
     - If some pending u has `best1 = INF` (no feasible candidate route and no new route): call the existing
       `reinsert(c)` for it (it scans all routes); if it fails, return false; remove u from pending; update the
       other rows for the changed route (below) and continue.
     - Otherwise pick u with the largest `regret = best2 − best1` (`best2 = INF` counts as infinite regret);
       ties (also among infinite regrets) → smaller `best1`. Insert it at its best option: `insertAt` or
       `openRoute`.
     - **Update** the other pending rows for the changed route ri (or the opened route):
       - row contains ri: if ri was among the row's best two (by EXACT value) and its new value is worse or
         PRUNED → recompute the whole row (pruned entries may now matter); otherwise recompute only that entry
         with `bound` = the row's second-best value without ri.
       - a new route was opened for c: add it as an entry to the rows of pending customers that have c among
         their `nbr` and fewer than `CAND_ROUTES` entries (compute it like an update).
       - if `liveRoutes()` reached K: `newCost = INF` for all pending; rows where the new route was among the
         best two → recompute the whole row.
     - Remove u from pending.
   - The row entries are only for routes that existed at the start or were opened in this recreate; routes
     never lose customers during recreate.
3. **Use it:** macro `REGRET_P` (default 0 = today). In `ruinAndRecreate`, before the current
   shuffle/sort branch: `if (REGRET_P > 0 && removed.size() > 1 && urand() < REGRET_P) ok = regretRecreate(removed);
   else { current code }`. Draw `urand()` only when `REGRET_P > 0`, so that the default keeps the exact random
   stream of 010 (verify: `REGRET_P` 0 build, `FIXED_ITERS=3000`, identical costs as in step 1).
4. **Debug check** `CHECK_REGRET` (non-EVAL): after each regret recreate, check that every removed customer is
   in exactly one route, `routeOf` agrees with the sequences, and every touched route's `total` equals a fresh
   `rebuild` of a copy (relative 1e-9). Run it on all tests with `REGRET_P=1` (normal time mode): no abort.
5. **Selection run (screening only):** non-EVAL binaries `REGRET_P` 0, 0.5, 1.0; `tools/compare.sh` on t06,
   t12, t18, t24, seeds 1–5, 4 parallel, once with `SLOW=4` and once with `SLOW=1`; `python3 build/score.py`.
   Candidate = best `SLOW=4` sum among 0.5 and 1.0, if not more than 1% worse on any test at `SLOW=1`.
6. **Deciding run:** candidate vs `REGRET_P` 0 on fresh seeds 6–15, at `SLOW=4` and at `SLOW=1`. Keep if the
   `SLOW=4` sum is > +0.015 and no test's mean cost is more than 1% worse in either regime.
7. Check t00/t04 (feasible; t04 must stay 2,536,421.96). If kept: set the default, commit (`feat: regret
   insertion in the recreate step (idea 013)`), `tools/run_all.sh 013` (parallel, ~20 s), commit
   results/log.csv, push. If not kept: default 0, commit the macro (`refactor:`), push. Never commit `task/`
   or `.env`.
8. Report: the score.py tables of all four runs, mean iterations per test and config, the fraction of
   iterations accepted per config at `SLOW=1` (stderr `R&R:` line, seed 1), the FIXED_ITERS identity numbers,
   and a short diff summary.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `096ca63` (insertion helpers, decision-identical), `9630385` (regret recreate behind `REGRET_P`,
  default 0 = the 010 behaviour). No logged run (nothing kept).
- **Results:** FIXED_ITERS=3000 identity held after both commits (t24 223,918,714 / 228,564,982 /
  220,551,785). `CHECK_REGRET` with `REGRET_P=1`: no abort, all feasible.

  Selection run, seeds 1–5 (mean cost; sum of seed-mean scores of t06, t12, t18, t24):

| REGRET_P | SLOW | t06 | t12 | t18 | t24 | Sum |
|---|--:|--:|--:|--:|--:|--:|
| 0 | 4 | 34.46M | 25.43M | 73.69M | 223.68M | 3.508 |
| 0.5 | 4 | 34.57M | 25.81M | 75.29M | 231.04M | 3.331 |
| 1.0 | 4 | 34.58M | 25.84M | 74.59M | 234.44M | 3.320 |
| 0 | 1 | 34.37M | 25.63M | 72.44M | 216.69M | 3.625 |
| 0.5 | 1 | 34.45M | 25.61M | 73.32M | 220.06M | 3.544 |
| 1.0 | 1 | 34.60M | 25.94M | 73.56M | 220.54M | 3.487 |

  Deciding run (for completeness), seeds 6–15, 0 → 0.5: `SLOW=4` sum 3.489 → 3.400 (t24 +2.1%), `SLOW=1`
  3.637 → 3.548 (t24 +2.0%, t18 +1.1%). Time per iteration ×2.2 (0.5) and ×3.3 (1.0). Accepted fraction rises
  (t24 0.70 → 0.75 → 0.79), new bests do not.

- **Verdict:** failed. Regret recreate is much costlier and not better per iteration; worse at both speeds.
- **Lessons:**
  - Regret ordering does not pay here: insertion costs are dominated by distance, routes are few per
    neighbourhood (2.6–3.7 candidate routes per reinsertion on average), so the "second best" is rarely a
    real alternative, and the evaluation is expensive.
  - The `mark` stamp in `reinsert` is never reset per call (a route that was a candidate of c in an earlier
    call is skipped). Measured by the main chat: candidate lists are never empty and the average candidate
    count is identical to a per-call stamp (t06 3.24, t12 3.05, t18 2.56, t24 3.72), because other customers
    overwrite the stamps in between: practically harmless; kept for decision identity.
  - Main-chat measurements after 013 (for 014 and later): only 0.3–0.8% of the reinsertions on t06/t12/t18
    and ~4% on t24 would be cheaper if capacity and duration were ignored (upper estimate) → softening the
    hard constraints has little potential. Evaluating the positions next to near neighbours first (exact,
    same decisions) gives only ×1.13 on t24 and is slower on the smaller tests.
