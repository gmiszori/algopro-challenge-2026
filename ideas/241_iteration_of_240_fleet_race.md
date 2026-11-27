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
