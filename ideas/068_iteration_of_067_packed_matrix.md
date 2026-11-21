# 068 – Pack the distance/time matrix into 5 bytes per entry

- **Parent:** 067
- **Date:** 2026-11-21

## Idea

Store each matrix entry in 5 bytes (d: 24 bits, max ~670 000 in our tests; t: 16 bits, max ~28 000) instead of
{int d, int t}, read with one unaligned 8-byte load plus shift and mask. Fallback to the 8-byte layout if a value
does not fit. Decision-identical.

## Why

066/067: the judge is memory-bound on the big tests; renumbering gave +30% work rate on t24. A 37.5% smaller
matrix (12.8 → 8 MB on t24) should cut cache misses further.

## Expected effect

Faster on the judge for N ≥ 800, slightly slower locally (extra instructions).

## Implementation notes

`PK(i, j)`, `packMatrix()` after `renumber()`; `D()`/`TT()` branch on `packOk`. Byte-identical outputs with
`PACK5` 0/1 on t04, t12, t24, g22, g23 (`FIXED_ITERS` 3000). Local fixed-work EVAL times +8–12%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `ac963ff`, judge probe `a6931ee` (reverted in `4f725ba`); code reverted.
- **Results:** judge times of the identical fixed-work run, 067 probe → 068 probe: test 6 0.877 → 0.980 s,
  12 0.693 → 0.740, 18 1.001 → 1.075, 21 2.096 → 2.376, 23 1.228 → 1.391, 24 3.180 → 3.655 (+15%). Every test
  slower (also the small ones, ~+10%).
- **Verdict:** failed.
- **Lessons:** after renumbering, the matrix accesses are local enough that the extra shift/mask/branch per
  lookup costs more than the smaller footprint saves; the judge is not purely memory-bound any more.
