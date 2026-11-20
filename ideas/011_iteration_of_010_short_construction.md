# 011 – Short construction phase, more search time

- **Parent:** 010
- **Date:** 2026-11-20

## Idea

`solve()` runs the multi-start cheapest-insertion construction until `constructEnd = 1.0` s, then ruin and
recreate until 8.5 s. Shorten the construction phase (macro `CONSTRUCT_END`) and give the time to ruin and
recreate.

## Why

- The construction result is far from the final one: on t24 the best start costs ~647M, the final solution
  ~217M; on t12 ~42M vs ~25.5M. The SA starts hot (6 · cost/N, about the size of a few route-day fees), so the
  start structure is largely destroyed anyway; multi-start (worth −5..−15% before 003) no longer matters.
- 1 s of 8.5 s is 12% of the time budget. The big tests are iteration-bound (doubling the time: −2% on
  t18/t24), and the judge machine seems slower (judge diagnosis after 007), so the search time matters most
  there.
- Note: `temp0 = TEMP_FACTOR · curCost / N` uses the start cost, so a worse start makes the SA slightly
  hotter (t24 starts vary by ~7%); the broad temperature optimum (3–10, idea 006) makes this harmless.

## Expected effect

- Iterations +10–13% on all tests; mean cost not worse on any test; t24/t18 slightly better (< 1%).
- Small effect → it needs more seeds to be seen: the deciding run uses 10 fresh seeds.

## Implementation notes

- Macro `CONSTRUCT_END` (default 1.0 = today) replacing the constant `constructEnd` in `solve()`. With 0, the
  loop still runs attempt 0 (and continues while no feasible solution is found, as today: the limit is then
  `searchEnd`). Check that this holds for the K-limited tests (t12 K = 11, t18 K = 22): attempt 0 may fail with
  `openWhenCheaper`, then the second `construct(order, false, …)` call runs, as today.
- Selection run: non-EVAL binaries with `CONSTRUCT_END` 1.0 (baseline), 0.3, 0.0; `tools/compare.sh` on t06,
  t12, t18, t24, seeds 1–5, scored with `python3 build/score.py`. Candidate = the best sum.
- Deciding run: candidate vs baseline, **seeds 6–15** (10 seeds). Keep if the sum is > +0.015 and no test's
  mean cost is more than 1% worse. (The change only moves time from construction to search, so a small
  positive sum is enough; 10 seeds halve the noise of the 008/009 confirmation runs.)
- Check t00 and t04 too (run_all): feasible, t04 unchanged at 2,536,421.96.
- If kept: set the default, commit (`perf: shorter construction phase (idea 011)`), `tools/run_all.sh 011`
  (if only the first test fails on time, rerun it), commit results/log.csv, push. If not: default stays 1.0,
  commit the macro (`refactor:`).
- Report: score.py tables of both runs, mean iterations per test, the start time of ruin and recreate per test
  (stderr of a non-EVAL run: the last `start N: ... (x.xxs)` line).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c43c0c0` (macro `CONSTRUCT_END`, default 1.0 = the 010 behaviour; no logged run, nothing kept).
- **Results:** selection run, seeds 1–5 (mean cost; sum of seed-mean scores of t06, t12, t18, t24):

| CONSTRUCT_END | t06 | t12 | t18 | t24 | Sum |
|---|--:|--:|--:|--:|--:|
| 1.0 (010) | 34.36M | 25.62M | 72.29M | 216.51M | 3.634 |
| 0.3 | 34.37M | 25.53M | 71.64M | 212.48M | 3.712 |
| 0.0 (one start) | 34.36M | 25.48M | 72.03M | 216.77M | 3.653 |

  Deciding run, seeds 6–15, 1.0 → 0.3: t06 34.36M → 34.36M, t12 25.62M → 25.39M (−0.9%), t18 72.54M →
  72.86M (+0.4%), t24 215.53M → 216.97M (+0.7%). Sum 3.6365 → 3.6297 (−0.007). Iterations at 0.3: +8–11%.
  R&R starts at 0.30 s instead of 1.00 s. With 0.0 the single start is feasible at once also on the
  K-limited t12/t18 (start costs: t06 43.2M, t12 42.6M, t18 139.0M, t24 533.5M).

- **Verdict:** failed (no measurable effect). The selection winner's big t24 gain (+0.046) vanished on fresh
  seeds. Only t12 improved in both runs (−0.9% / −0.4%), too little to keep.
- **Lessons:**
  - +10% iterations is not measurable with 10 seeds; together with 010 (t24 ×1.2–1.56 iterations, −0.7%):
    locally, raw speed gives at most ~1% now. The big remaining gaps need better search moves, not only speed.
  - Third false winner in a row from the 5-seed selection run (008, 009, 011): the max over configs on the
    same seeds is inflated by ~0.05. Treat selection runs as screening only.
