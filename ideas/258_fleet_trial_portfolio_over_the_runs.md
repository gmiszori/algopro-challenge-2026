# 258 – Fleet trial portfolio over the runs

- **Parent:** 193 (three runs for N ≤ 700), 050 / 170 / 243 (fleet trial), 256
- **Date:** 2026-11-28

## Idea

For N ≤ 700 the search runs three times from the same start and keeps the best. Each run makes one fleet-minimisation trial at
40% of its time. Let run 2 skip the trial, so that the three runs no longer all take the same fleet decision.

## Why

On the test-7 analog y7q1 (256 code, judge-level fixed work) the three runs of a seed agree on the fleet: seed 1 has 8 routes at
40% in every run, the trial cuts to 7 and is kept (the comparison against the earlier best is biased by the cooling, 170 / 243),
and all three runs end at 24.43M with 7 routes; seed 2 has 7 routes at 40%, the trial to 6 is undone, the runs grow back to
8 routes and all end at 24.12–24.15M, 1.3% cheaper. The runs share the start, and the start's fleet seems to set the decision. A
fair race (243) was neutral on average, but a portfolio only has to be right in one of three runs: where the trial is right,
two runs still make it; where it is wrong, one run escapes.

## Expected effect

K-limited small instances −0.1 to −0.3%, others about neutral (best of two trial runs instead of three). Rule, fixed in advance:

- **Stage 1:** `-DFM_SKIP_RUN=2` against 256 (`19058fe`), fixed work at judge level, seeds 8401–8404 on the 19 N 110
  K-limited instances of 256 (`CAL=y07`), y06 / y08–y10, the 20 gen14 instances (`CAL=y06` / `y07`), and z11a–d … z15a–d
  (gen10, N 400–600, own calibration lines): 63 instances, 252 pairs. Goes on if all 252 pool to ≤ −0.08% with t ≤ −1.5 and no
  group (N 110 K-limited, small K = N, gen14, each of z11–z15) is worse than +0.15%. If the K-limited instances (N 110 and v07)
  pool to ≤ −0.15% with t ≤ −2 while the others pool worse than +0.03%, it goes on narrowed to K < N instead.
- **Stage 2:** fresh seeds 8411–8416 on the same 63 instances (plus y01–y05, 2 seeds, which must keep their cost); adopt if the
  pool (or the K < N pool for the narrowed rule) is ≤ −0.06% with t ≤ −2.0 and no group worse than +0.15%.
- **Judge:** head to head with 256, at least 20 + 20 alternating (totals only); 256 is the last submission unless the new mean is
  at least 256's in that series.

## Implementation notes

A global run number set in `solve()`'s run loop; `ruinAndRecreate` starts with `fmDone = (R ≥ 3 && run == FM_SKIP_RUN)`
(default 0 = off). With R ≤ 2 (N > 700) nothing changes.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
