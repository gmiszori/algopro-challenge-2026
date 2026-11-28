# 247 – `RUIN_MAX` 40 for the single-run instances (N > 1000)

- **Parent:** 246, 238
- **Date:** 2026-11-28

## Idea

`RUIN_MAX` 40 instead of 85 when N > `RESTART_N2` (1000; one search run), 85 below. One variable `ruinMax`, set in `main`.

## Why

246: on the real t24 `RUIN_MAX` 40 is −0.70% (t −4.7) and −0.42% (t −2.7) on two independent 64-seed samples; the big K = N analogs
were +0.10% (se 0.24, 40 pairs). 238 found smaller ruins helpful on the hungry urban test bed and harmful on the N ≤ 1000 types 19 and 23
of gen12 (+1.9 / +1.3%), so the change is limited to the single-run group (the hidden set's group 5, N 1200–1500); for N ≤ 1000 the
release is unchanged.

## Expected effect

t24 −0.4%; the other N > 1000 types within ±0.15%. Rule, fixed in advance, all on fresh seeds: t24 seeds 6201–6264; k21–k25 a/b seeds
6201–6208 (80 pairs); nestedH_1–4 and gen240/nH_32375, nH_32376, nL_32377, nL_32378 seeds 6201–6204 (32 pairs). Adopt if t24 is
≤ −0.2% with t ≤ −2.0 and the other 112 pairs pooled are ≤ +0.15% with t ≤ +1.5. Then the judge head to head (20 + 20 alternating with
the release, totals only); the change stays only if its mean is at least the release's in that series, otherwise the release is last.

## Implementation notes

`static int ruinMax = RUIN_MAX;` replaces `RUIN_MAX` in `ruin` and in the pool repair of `fleetMin` (as 239); `main` sets it to
`RUIN_MAX_BIG` 40 after `readInput` when N > `RESTART_N2`. For N ≤ 1000 the decisions are the release's.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/r47.cpp`; checked identical to the 246 variant on t24 and to the release on k17a).
- **Results:** fixed work at judge level, fresh seeds, no invalid output: t24 (6201–6264) **−0.062%** (se 0.180, t −0.34); the other
  112 pairs +0.036% (se 0.148): k23a +1.18, k23b +2.00, k24b +1.46%, k25a −0.98%, nestedH_1–4 −1.56 / −1.89 / −0.73 / −0.24%,
  nH / nL −0.52 / −0.95 / +0.92 / −0.89%.
- **Verdict:** failed (t24 −0.06% against ≤ −0.2% with t ≤ −2.0).
- **Lessons:** three 64-seed samples of the same change on t24 gave −0.70 (best of nine variants), −0.42 and −0.06%: the two unbiased
  ones average −0.24% (t about −2.0). Even 64 seeds per sample swing by ±0.3% on t24; the winner's curse of a nine-variant screen is
  about 0.3%. Smaller ruins are steadily worse on the rare-visit rural type 23 (+1.2 to +2.0% in 246 and here) and better on the hungry
  urban bed.
