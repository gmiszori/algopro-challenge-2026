# 009 – Occasional removal of big routes

- **Parent:** 007
- **Date:** 2026-11-20

## Idea

The "whole route" ruin (20% of the iterations) removes a random route only if it has at most 40 customers;
otherwise it removes a single random customer. Make the removal of a big route (more than 40 customers)
happen with a probability `BIG_ROUTE_P` instead of never:

```
route branch: pick a random route ri
  if size(ri) <= ROUTE_REMOVE_MAX (40)       -> remove the whole route (as today)
  else if urand() < BIG_ROUTE_P             -> remove the whole route (new)
  else                                       -> remove one random customer (as today)
```

## Why

- Fees are about half of the cost, and almost every route runs every day; opening or closing a route is the
  largest single change, but most routes have 45–120 customers, so today they can only be dissolved by many
  small ruins in a row.
- 007 tried "any size" (BIG_ROUTE_P = 1): t18 −2.6%, t12 −0.6%, but t24 +1.3% (t24 has 28 routes of ~45
  customers each; dissolving one costs a lot of iterations and is rarely accepted). A lower probability should
  keep most of the t18/t12 gain and avoid the t24 loss.
- t12 is our weakest local test (G/X 0.954–0.965). Two long rural routes there (≈ 600 km/day, 3–4 stops/day)
  cost about 56% of the total for 57 of 467 customers: their composition is worth reorganising as a whole.

## Expected effect

- Some BIG_ROUTE_P in 0.1–0.5 beats 007 by ≥ 0.03 in the 5-seed score sum on fresh seeds, with no test more
  than 1% worse; t18 and t12 improve, t24 neutral.

## Implementation notes

- New macro `BIG_ROUTE_P` (default 0 = today's behaviour). In `ruin()`, route branch: replace
  `if ((int)cur[ri].seq.size() <= ROUTE_REMOVE_MAX)` by
  `if ((int)cur[ri].seq.size() <= ROUTE_REMOVE_MAX || urand() < BIG_ROUTE_P)`. (Draw `urand()` only when the
  route is big, so the default keeps the exact random stream of 007.)
- Selection run: non-EVAL binaries for BIG_ROUTE_P 0 (baseline), 0.1, 0.25, 0.5, `tools/compare.sh` on t06,
  t12, t18, t24 with seeds 1–5, at most 4 parallel, scored with `python3 build/score.py`.
- Pick the best sum; it is a candidate only if it beats the baseline by > 0.03 in the selection run.
- **Confirmation run (decides):** candidate vs baseline on fresh seeds 6–10. Keep it only if the sum is
  > +0.03 and no test's mean cost is more than 1% worse. (008 lesson: the selection run overstates the winner.)
- If kept: set the default, commit, `tools/run_all.sh 009` (if only the first test fails on time, rerun it:
  macOS first-launch overhead), commit results/log.csv, push. If not kept: leave the default at 0, still commit
  the macro (`refactor:`), and report.
- Report the score.py tables of both runs, mean iterations, and route counts per test of seed 1 (stderr
  `routes=`) for the baseline and the candidate.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `b1c5ea3` (macro `BIG_ROUTE_P`, default 0 = the 007 behaviour; no logged run, nothing kept).
- **Results:** selection run, seeds 1–5 (mean cost; sum of seed-mean scores of t06, t12, t18, t24):

| BIG_ROUTE_P | t06 | t12 | t18 | t24 | Sum |
|---|--:|--:|--:|--:|--:|
| 0 (007) | 34.41M | 25.58M | 72.91M | 215.39M | 3.623 |
| 0.1 | 34.38M | 25.40M | 72.08M | 219.90M | 3.620 |
| 0.25 | 34.38M | 25.63M | 72.79M | 218.17M | 3.591 |
| 0.5 | 34.40M | 25.36M | 72.10M | 216.11M | 3.668 |

  Confirmation run, seeds 6–10: 0 → 0.5: t06 34.36M → 34.38M, t12 25.62M → 25.68M, t18 73.26M → 72.66M,
  t24 215.13M → 220.06M (+2.3%). Sum 3.615 → 3.568 (−0.047). Iterations with 0.5: t12 −22%, t18 −28%,
  t24 −15%. Routes (seed 1): t06 8 → 7, t24 27 → 29.

- **Verdict:** failed. The selection winner (+0.045) lost on fresh seeds (−0.047, t24 +2.3%). Only t18
  improved in both runs (−1.1%, −0.8%).
- **Lessons:**
  - The confirmation run on fresh seeds caught a false winner again (008 lesson confirmed): keep it.
  - Dissolving big routes costs many iterations; t24 (iteration-bound) always pays for that. t18 likes it.
    A size-dependent choice would be tuning to tests; not pursued.
  - The judge diagnosis (big tests iteration-bound, slower judge machine) makes iteration-hungry moves even
    less attractive: speed comes first.
