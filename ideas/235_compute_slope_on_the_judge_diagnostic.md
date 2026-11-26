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

- **Commit:** `ad2d103` (`SEARCH_END` 2.5), ten submissions 19:33–19:52 UTC; release source back in `e091095`, resubmitted as the last
  submission at 19:58 UTC. Local runs: `build/x235/base`, `build/x235/q`, with
  each instance's own calibration line (k20a, k22a, p20a, …), not `r20_urban_many` / `r22_urban_many` as the notes said.
- **Results:** totals: quarter time 89.256 (10 draws, 88.36–90.28) against 91.469 (50 release draws). Cost change per test from the
  mean points, (s_release / s_quarter)^(1/3) − 1, with its se:

  | Test | Release | Quarter | Cost | se |
  |---|--:|--:|--:|--:|
  | **22** (urban, many windows, N 1350) | 3.392 | 3.066 | **+3.42%** | 0.54 |
  | 7 (urban, afternoon, short day, N 110, K 10) | 3.704 | 3.381 | +3.09% | 0.36 |
  | 24 | 3.485 | 3.237 | +2.50% | 0.50 |
  | 21 | 3.484 | 3.322 | +1.60% | 0.31 |
  | **20** (same type as 22, N 984) | 3.539 | 3.386 | **+1.48%** | 0.27 |
  | 15, 19, 25, 17 | | | +1.0 to +1.4% | 0.25–0.43 |
  | 11, 13, 14, 16, 23 | | | +0.5 to +0.9% | 0.14–0.33 |
  | 6, 8–10, 12, 18 | | | +0.1 to +0.3% | |
  | 1–5 | | | 0 | |

  Local analogs at fixed work, quarter against full (seeds 2351/2352, no invalid output): k20a/b +1.20%, k22a/b +1.52%, p20a–d +1.20%
  (all 16: +1.28%).
- **Verdict:** compute-starved, by the rule fixed in advance: test 22 loses 3.42%, 2.3× test 20 (1.48%) and 2.7× the analogs (1.28%).
  The margin is about one se (0.54), so the factor is between about 1.6 and 3.
- **Lessons:** the real test 22 needs far more search than our analogs of its type: the analogs' slope matches test 20, not 22, so
  every earlier screen of the type ran on instances that do not show 22's problem. Two quarter-time doublings cost 3.4%, about
  1.7% per doubling, which is the size of the rivals' lead (1.8%): a solver twice as effective per second on 22 would close it. Test 7
  (small, K 10, afternoon windows) and 24 are steep too. Next: an analog with 22's slope (what makes it hungry: stops per route-day,
  window count, Budapest geometry), then a profile and work allocation on it.
