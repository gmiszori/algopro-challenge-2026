# 252 – The route partition for 700 < N ≤ 1000, larger fresh sample

- **Parent:** 251
- **Date:** 2026-11-28

## Idea

251 unchanged (`SP_N` 1000).

## Why

251: −0.070% (t −1.34, 186 pairs), the size of the effect the partition has for N ≤ 700 (210, 211), with a t limited by the sample.

## Expected effect

About −0.05%. Rule, fixed in advance, only on fresh seeds 7011–7022 (the same 31 instances, 372 pairs; 251's pairs do not count):
adopt if pooled ≤ −0.02% with t ≤ −2.0 and no type (k16–k20, p16–p20, t18) worse than +0.15% with t ≥ 2.0. Then memory and time
on N 1000 / Q 40 (judge build, 8 copies at once) and the judge head to head (20 + 20 alternating with the release, totals only);
the change stays only if its mean is at least the release's in that series, otherwise the release is last.

## Implementation notes

As 251.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`build/x240/sp1000`).
- **Results:** fixed work at judge level, fresh seeds 7011–7022, 372 pairs, no invalid output: pooled **+0.049%** (se 0.040, t +1.21);
  by type k16 −0.11, k17 +0.24, k18 −0.07, k19 +0.19, k20 +0.14, p16 +0.09, p17 +0.05, p18 +0.05, p19 −0.01, p20 +0.02, t18 ±0%
  (no type with |t| above 1.3).
- **Verdict:** failed: 251's −0.07% was noise; together the two samples are −0.01%.
- **Lessons:** with two runs the pool holds fewer and more similar routes than with three runs for N ≤ 700, and the reserved 0.2 s
  cost as much as the partition finds.
