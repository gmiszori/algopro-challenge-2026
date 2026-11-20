# 007 – Ruin size, candidate routes and whole-route removal for the hot SA

- **Parent:** 006
- **Date:** 2026-11-20

## Idea

Re-check the three structural knobs of ruin and recreate, which were set in 003 for a near-pure descent and
never revisited:

- `RUIN_MAX`: the number of removed customers is `1 + irand(min(N, RUIN_MAX))`, today 20.
- `CAND_ROUTES`: `reinsert` scans the routes of the customer's nearest neighbours, at most 20 routes, today 20.
- `ROUTE_REMOVE_MAX`: the "whole route" ruin (20% of the iterations) removes a route only if it has at most 40
  customers, otherwise it removes a single random customer; today 40.

Coarse one-at-a-time test from the 006 baseline, then combine the knobs that win.

## Why

- 006 showed that the search design, not only its speed, decides the result: a start temperature of the order
  of route-day fees improved every test by 1–5%. The other knobs were tuned implicitly for the old cold search.
- Whole routes are big: in the 006 solutions most routes have 45–120 customers (t18: 9 of 14 routes have
  more than 40), so the whole-route ruin almost never fires on t12/t18 and the search cannot close a route in
  one step. Fees are about half of the cost, and a route usually runs every day (t24: 28 routes, 28 cars every
  day), so closing or opening a route is the biggest single change of cost.
- Candidate routes: with only 28 routes on t24 (8 on t12), 20 candidate routes means nearly all routes are
  scanned; fewer candidates means more iterations (doubling the time gave −2% on t18/t24, 0 on t12).
- Ruin size 20 is the same for N = 25 and N = 1263.

## Expected effect

- At least one knob changes: sum of the seed-mean scores over t06, t12, t18, t24 up by ≥ 0.03 vs 006.
- Guess: whole-route removal of any size helps t18/t12 (route count can change); fewer candidate routes help
  t24 (more iterations); ruin size is flat.

## Implementation notes

- Make the three values macros with today's defaults (`RUIN_MAX 20`, `CAND_ROUTES 20`, `ROUTE_REMOVE_MAX 40`)
  so they can be set with `-D`. In `ruin()`: `int k = 1 + irand(min(N, RUIN_MAX));` and the route branch
  `if ((int)cur[ri].seq.size() <= ROUTE_REMOVE_MAX)`. In `reinsert()`: `if ((int)cand.size() >= CAND_ROUTES)
  break;`. Nothing else changes (the "all routes" fallback when no candidate route is feasible stays).
- Stage 1 (one knob at a time, all others at default): build non-EVAL binaries
  `g++-16 -std=c++20 -O2 -D... -o build/k_<name> src/utvonal.cpp` for
  - baseline (no -D),
  - `RUIN_MAX` 10 and 40,
  - `CAND_ROUTES` 6 and 10,
  - `ROUTE_REMOVE_MAX` 15 and 100000 (any size).
  Run `tools/compare.sh "<all 7 binaries>" "t06_budapest t12_budapest t18_budapest t24_kecskemet" "1 2 3 4 5" 4`
  and score it with `python3 build/score.py FILE` (seed-mean cost / score per test, sum of mean scores; it
  already exists in build/).
- A knob value **wins** if its sum beats the baseline's by > 0.03 **and** no test's mean cost is more than 1%
  worse than the baseline's (robustness rule in CONCEPT.md). Per knob take at most one value (the better sum).
- Stage 2 (only if ≥ 2 knobs win): the combination of the winners vs the baseline vs the best single winner,
  seeds 1–5 (new seeds `6 7 8 9 10` are also fine, but use the same seeds for all binaries). Keep the
  combination only if it beats the best single winner by > 0.03 and also meets the 1% rule.
- If nothing wins, keep the defaults (the macros may stay) and report.
- Set the chosen defaults, commit, `tools/run_all.sh 007` (all feasible), commit results/log.csv, push. Then a
  final `tools/compare.sh "build/v006 build/v007" "<4 tests>" "1 2 3 4 5" 4` with build/v006 rebuilt from
  commit `98efb56` and build/v007 from the new commit (non-EVAL), scored with score.py.
- Report all raw lines, the score.py tables, iteration counts per config (mean per test) and route counts of
  the final solutions (from the stderr `routes=` line) if they differ from 006.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
