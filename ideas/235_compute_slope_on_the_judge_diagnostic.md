# 235 – Compute slope on the real tests (judge diagnostic, focus test 22)

- **Parent:** none (diagnostic; uses the 50-submission series of `eeed51f`)
- **Date:** 2026-11-26

## Idea

Submit the release code with `SEARCH_END` 2.5 s instead of 9.9 s (a quarter of the search) ten times and compare every test's mean
points with the 50 release draws. The cost change per test, (s_release / s_quarter)^(1/3) − 1, is the compute slope of the **real**
preliminary tests, which we cannot run locally. The same pair (release vs quarter) runs locally at fixed work on the generated analogs
of types 20 and 22 (gen12 k20a/b, k22a/b; gen13 p20a–d), so the real slope of tests 20 and 22 can be set against the analogs'.

## Why

Last 50 submissions per team (2026-11-26 18:20 UTC): on test 22 three teams are far ahead of us (Brandschott 3.570, Quantum AI about
3.55, marciprim up to 3.50; we 3.390), about 1.8% cheaper, and Brandschott has been there since the targets changed. On test 20,
the same instance type by the statement ("főleg városi ügyfelek, sok egyedi időablak", Miskolc, N 984), we are level (3.538 vs 3.545).
Our analogs of both are the same generator type and give the same method gap (10× compute −1.6%), so they do not explain why 22 alone
lags. Either the real test 22 is starved for compute (N 1350, Budapest geometry, 40 days: a steeper slope than our analogs) or the
rivals have something structural that pays on 22 only. Only the real test can tell these apart, and the quarter-time build is a
plain, legitimate submission.

## Expected effect

Analogs (to be measured locally): quarter work about +1% cost on k20/k22. Decision, fixed in advance:

- **Compute-starved:** real test 22's quarter-time cost increase is at least twice that of real test 20 and at least twice the analogs'
  mean → next ideas are speed and work allocation for N > 1200 with many windows (the release's single run, the ruin size cap).
- **Not compute-starved:** test 22's increase within ±50% of test 20's / the analogs' → the gap is method or basin; next is a
  structural look (construction and route shapes), not speed.
- Anything in between is reported as inconclusive.

Side result: the slope of every other test (19, 23, 24 are the next gaps).

## Implementation notes

Commit A: `SEARCH_END` 2.5 (nothing else); `run_all.sh` logged for `tools/submit.py`; ten submissions with `--no-wait`, 121 s apart.
Commit B: revert to the release source; one release submission as the **last** submission, so the hidden-set entry stays the release
code. Scores from the ranking server's `/sublist` (per test). Local: both sources built non-EVAL, fixed work at judge level
(`tools/fw_run.sh`, calibration lines `r20_urban_many` / `r22_urban_many`), seeds 2351 and 2352.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
