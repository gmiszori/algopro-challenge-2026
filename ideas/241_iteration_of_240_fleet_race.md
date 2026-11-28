# 241 – Fleet race: squeezed and release search from the same state, the cheaper goes on

- **Parent:** 240
- **Date:** 2026-11-27

## Idea

240 found that on deadline-bound, fee-heavy instances the search keeps 3–4 routes too many, while on the other big types its fleet
is right; a gate tuned on the judge's tests is not allowed. Here the run decides by itself:

- At `FM_AT` (40%), only for N > `RESTART_N2` (one search run), the current solution is measured: fees (S of every running car-day)
  as a share of the cost, and the mean car-day duration (return − τ) / M. If fees ≥ `RACE_FEE` 0.55 of the cost and the mean
  duration ≤ `RACE_DUR` 0.8 M, a race starts; otherwise nothing changes (the release's decisions).
- Line 1: the squeeze of 240 (cap = live routes − `RACE_D` 4, one removal per `SQ_STEP`, the cap kept) for `RACE_T` of the search.
- Line 2: back to the state at the start of the race, with its best, and the release search (its fleet-minimisation attempt and
  trial) for `RACE_T`, on the same temperatures (the clock is shifted back).
- The line with the lower current cost goes on; the best of both is kept; the rest of the temperature schedule is stretched over the
  remaining time.

## Why

240's traces (natural against squeezed from the same state, 13 instance types, 2 seeds): comparing the current costs at 60%
(20% after the squeeze) picks the line with the lower final cost in 25 of 26 runs (wrong: k19a seed 5502, squeeze +3%). The features
at the end of a natural run put nestedH_1–4 at fees 0.60–0.81 and duration 0.74–0.77 M; every other big K = N analog (k21–k25, t24)
has fees 0.39–0.55, so for N > 1000 only the hungry type races. Types 17 and 19 (N ≤ 1000, where the squeeze by 4 loses) are excluded
by N. The race costs the losing line's `RACE_T` of compute on the instances that race.

## Expected effect

On the raced instances (nestedH) −1.5 to −2% (240's squeeze −2.4%, minus the race's compute); every other instance identical.
Rule, fixed in advance:

- **Stage 1:** `RACE_T` 0.2 and 0.15 against the release, fixed work at judge level, nestedH_1–4, k21a/b–k25a/b, t24, seeds
  5501–5504. Non-raced instances must be identical (otherwise a bug). The better `RACE_T` goes on if its raced pairs are at most −1.0%
  with t ≤ −2.0.
- **Stage 2:** fresh seeds 5511–5516 on the same instances plus two new hungry instances (`nested`, daily 0.28, generator seeds 32375,
  32376) and two at a quarter visit load (`nested`, daily 0.12, seeds 32377, 32378). Adopt if the raced pairs are at most −0.8% with
  t ≤ −2.0 and no instance is worse with t ≥ 2.0.
- **Judge:** ten submissions (totals only, our policy); the change stays if their mean is not below the release's pooled mean 91.452 by
  more than 0.16 (two se of the difference); otherwise the release goes back.

## Implementation notes

`capK` as in 240. The race keeps the line-1 state, its cost and best in `raceS`, `raceCost`, `raceBest`, `raceOut`; the stall reset is
off in line 1. The release line runs with `frac` computed from a clock shifted by line 1's duration; after the decision `frac` runs
linearly from its value to 1 at the end of the search. When the gate does not hold, `race` = 4 and the clock is the release's.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `211ddc7` (race on, `RACE_T` 0.2), ten submissions 11:12–11:59 UTC 2026-11-27 (5-minute gap since that morning);
  reverted in `76e7ab9`, release resubmitted as the last submission (12:05 UTC).
- **Results:** stage 1 (seeds 5501–5504): raced pairs `RACE_T` 0.2 −1.82% (se 0.46, t −3.9, n 16), 0.15 −1.69%; all non-raced
  instances (k21–k25 a/b, t24) identical. Stage 2 (seeds 5511–5516, 8 instances): raced pairs **−1.20%** (se 0.26, t −4.7, n 45);
  nestedH_1/2/4 −2.0 to −3.0%, nestedH_3 −0.4%, the fresh hungry nH_32375 +0.36%, nH_32376 −0.61%, quarter-load nL −0.2 / −0.6%.
  Robustness: fuzz 40/40, 12 generated big instances (race fired on the nested ones) valid, times ≤ 9.91 s; ASan / UBSan clean.
  **Judge: ten draws mean 91.264 (sd 0.228, 90.94–91.66) against the release's 112 draws 91.451 (sd 0.236): −0.187, se 0.075.**
  Side screens (none adopted): earlier race starts (25 / 30%) −0.4 / −1.0% on nestedH (worse than 40%); depth 1 / 2 / 4 races for
  N ≤ 1000 on types 17–19 +0.03 to +0.18%; ungated depth 1 / 2 races on big rural types ±0.07%; on the test-7 analogs +0.04 / +0.06%.
- **Verdict:** failed: the judge mean is below the release's by more than the rule's 0.16.
- **Lessons:** a change that passes both local stages cleanly can still lose on the judge (2.5 se here): the local hungry test bed is
  not the judge's test 22 (or the race fires on judge tests our analogs do not represent). Totals only were read; which tests moved is
  not known and was not looked at.
- **Second series (user's order 2026-11-27: "try it again with 20 submissions"):** the same code (`d7e8778` = `211ddc7`), twenty
  submissions 12:55–14:34 UTC: mean **91.427** (sd 0.172, 91.09–91.82), −0.023 against the release (se 0.044). All 30 draws: **91.372**
  (sd 0.204) against the release's 113 draws 91.450: **−0.077, se 0.043, t −1.8**. Decision rule stated before the series: keep 241 only
  if its 30-draw mean is above the release's; it is not, so the release is the last submission again (`6619564`, 14:40 UTC).
  The two series differ by 0.16 (se 0.08): the first ten were partly bad luck, but no gain shows; on the judge the race is at best
  neutral.
- **Third series, head to head (user's order 2026-11-27: 100 submissions, "alternate both"):** 241 (`d7e8778`) and the release
  (`6619564`) alternated, 15:27–23:59 UTC, release last. 241: 50 draws **91.463** (sd 0.237, 90.89–92.06); release: 50 draws
  **91.460** (sd 0.206, 90.99–91.94); difference **+0.003, se 0.044** (paired over the 50 adjacent pairs −0.003 release − 241, se 0.040).
  All draws so far: 241 80 draws 91.429, release 164 draws 91.453: −0.024, se 0.031. **No difference either way**; the first ten
  draws (91.264) were bad luck. The release stays the last submission (it is equal and validated longer). One 241 draw, 92.06, is our
  best leaderboard entry (second at 00:05 UTC 2026-11-28 behind Brandschott's 92.14).
