# 245 – Split starts for K = N only above N 1000

- **Parent:** 244
- **Date:** 2026-11-28

## Idea

As 244, but the split starts run for K = N only when N > `RESTART_N2` (1000, the single-run instances): `if (K < N || (SPLIT_ALL &&
N > RESTART_N2))`. Below that the release is unchanged.

## Why

244's stage 1: N > 1000 pooled −0.37% (t −1.75, 46 pairs; t24 −0.42%, nestedH −0.8 to −1.9%), the losses were all on type 17
(N ≈ 800). The threshold is the existing one between the single-run and the multi-run instances, but the subset was chosen after
seeing 244's data, so it is tested again on fresh seeds only.

## Expected effect

N > 1000: −0.2 to −0.5%; everything else identical. Rule, fixed in advance:

- **Stage 1 (fresh):** t24 seeds 5631–5646, k21–k25 a/b and nestedH_1–4 seeds 5711–5714, the fresh instances gen240/nH_32375,
  nH_32376, nL_32377, nL_32378 seeds 5711–5714 (88 pairs). Goes on if pooled ≤ −0.15% with t ≤ −1.5 and no instance type worse than
  +0.5%.
- **Stage 2:** seeds 5751–5758 on the same instances (t24 5651–5666). Adopt if pooled ≤ −0.15% with t ≤ −2.0.
- **Judge:** head to head, 20 + 20 alternating with the release (totals only), release last unless the new mean is at least the
  release's in that series.

## Implementation notes

`build/x240/spl.cpp` with the N condition; one line in `solve()`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/spl.cpp`, `spl2`).
- **Results:** stage 1 on fresh seeds, 88 pairs, no invalid output: pooled **−0.153%** (se 0.141, t −1.09). t24 **+0.34%** (16 seeds);
  k21–k25 a/b −0.21 to +0.24% except k24b +1.50%; hungry urban instances −0.82 / +0.77 / −1.05 / −1.49% (nestedH_1–4), −0.80 / −0.60%
  (nH_32375 / 6), −0.65 / −1.28% (nL_32377 / 8).
- **Verdict:** failed (t −1.09 against ≤ −1.5).
- **Lessons:** on t24 the split start is neutral (−0.42% in 244, +0.34% here: noise of about ±0.4% per 16 seeds); its only steady
  effect is on the hungry urban test bed (−0.6 to −1.5%), which did not predict the judge twice (240, 241).
