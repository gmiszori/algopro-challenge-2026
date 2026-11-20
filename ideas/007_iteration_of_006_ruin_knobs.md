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

- **Commit:** `8866171` (three macros; only `RUIN_MAX` changed, 20 → 40), log `36a8b42` (results/log.csv,
  idea 007, 2026-11-20).
- **Results:** logged run:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 (rerun; first run timed out, see below) | 0.9091 | 0.751315 | 8.53 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,351,492.99 | 0.9781 | 0.935796 | 8.52 |
| t12 | 25,577,319.81 | 0.9540 | 0.868169 | 8.51 |
| t18 | 71,193,086.92 | 0.9875 | 0.962836 | 8.52 |
| t24 | 213,862,750.99 | 0.9819 | 0.946787 | 8.52 |

  Sum of the 5 local scores: 4.6827 (006: 4.5930).

  Stage 1, one knob at a time, seeds 1–5 (mean cost; sum = Σ seed-mean scores of t06, t12, t18, t24):

| Config | t06 | t12 | t18 | t24 | Sum | Iterations t24 |
|---|--:|--:|--:|--:|--:|--:|
| baseline (006) | 34.35M | 25.87M | 74.42M | 221.8M | 3.469 | 23.5k |
| RUIN_MAX 10 | 34.34M | 25.88M | 75.98M | 221.9M | 3.417 | 36.7k |
| **RUIN_MAX 40** | 34.34M | 25.78M | 72.04M | 216.0M | **3.635** | 14.6k |
| CAND_ROUTES 6 | 34.40M | 25.94M | 73.72M | 218.5M | 3.522 | |
| CAND_ROUTES 10 | 34.39M | 25.66M | 73.96M | 219.0M | 3.535 | |
| ROUTE_REMOVE_MAX 15 | 34.34M | 25.78M | 73.95M | 223.0M | 3.481 | |
| ROUTE_REMOVE_MAX any | 34.38M | 25.71M | 72.49M | 224.8M | 3.519 | |

  Winners by the criteria fixed in advance (sum > +0.03 and no test > 1% worse): RUIN_MAX 40 (+0.166) and
  CAND_ROUTES 10 (+0.066). ROUTE_REMOVE_MAX "any" failed the 1% rule (t24 +1.3%). Stage 2: RUIN_MAX 40 alone
  3.614, with CAND_ROUTES 10 3.622 (+0.008 < 0.03) → only RUIN_MAX 40 kept. Baseline reruns differ by ~0.01
  in the sum (seed noise).

  Final comparison, seeds 1–5, 006 → 007 mean cost (mean score): t06 34.37M → 34.35M (0.934 → 0.936), t12
  25.79M → 25.51M (0.847 → 0.875), t18 73.76M → 72.61M (0.866 → 0.908), t24 220.94M → 216.25M (0.860 →
  0.916). Sum 3.508 → 3.635. Iterations about −40% on every test (t24 22.7k → 13.4k). Routes (seed 1): t18
  12 → 13, t24 29 → 28, others unchanged.

  t00 timeout: the first run of `run_all.sh` (t00, the first test after compiling) was killed at 10.02 s. Not
  reproducible in ~125 reruns. Cause: macOS overhead on the first launch of a freshly built binary (measured
  by the main chat: two fresh builds, first run 8.82 / 8.68 s, second run 8.51 / 8.51 s; earlier logged first
  runs 8.53–9.16 s). It happens before the solver's clock starts and does not exist on the judge's Linux.

- **Verdict:** worked. Every test improves in the seed means (t06 −0.04%, t12 −1.1%, t18 −1.6%, t24 −2.1%);
  sum +0.13. The expectation "≥ 0.03" was met, but by a different knob than guessed: ruin size, not
  whole-route removal.
- **Lessons:**
  - With a hot SA, bigger ruins pay off even with 40% fewer iterations; smaller ruins (10) lose. The optimum
    is not bracketed from above (10 < 20 < 40): try larger values.
  - Whole-route removal of any size helps t18 (−2.6%) but hurts t24 (+1.3%): the route count is not the main
    lever on t24 (28 routes, all running every day).
  - Fewer candidate routes alone helps (more iterations), but not on top of RUIN_MAX 40.
  - The sum over 4 tests has a seed noise of about ±0.01 with 5 seeds; the 0.03 threshold is about right.
