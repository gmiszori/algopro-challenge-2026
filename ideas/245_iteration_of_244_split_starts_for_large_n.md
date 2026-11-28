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
