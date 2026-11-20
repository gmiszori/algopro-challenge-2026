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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
