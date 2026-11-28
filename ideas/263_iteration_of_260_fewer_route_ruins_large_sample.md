# 263 – Fewer whole-route ruins on small instances, large sample (iteration of 260)

- **Parent:** 260 (variant D)
- **Date:** 2026-11-28

## Idea

`R_STR` 0.90 instead of 0.75 for 100 ≤ N < 236: the whole-route ruin takes 10% of the moves instead of 25%, the strings get the
rest. In 260 it was the best of seven variants: −0.047% (se 0.037, t −1.28, 172 pairs), every group ≤ 0.

## Why

The best of seven is biased (winner's curse, 194 / 246–249); a large fresh sample tells whether anything is left. On K-limited N 110
instances with routes of about 11 customers a whole-route ruin removes a tenth of the instance and is a large move like the ruins
256 made smaller.

## Expected effect

−0.03 to −0.05% if real. Rule, fixed in advance (large-sample bar as in 209):

- **Stage 1 (only stage):** `-DR_STR=0.90` against 256 (`19058fe`), fixed work at judge level, fresh seeds 9001–9012 on the 43
  instances of 259 / 260 (516 pairs). Goes to code if pooled ≤ −0.04% with t ≤ −2.5, instance-level t ≤ −2.0 (43 instance means)
  and no group worse than +0.05%.
- **Then:** the rule as code for 100 ≤ N < 236 only, guards y01–y05, z11a, k23a (2 seeds, identical cost), fuzz, and the judge head
  to head with 256 (at least 20 + 20 alternating, totals only); 256 stays last unless the new mean is at least 256's.

## Implementation notes

Stage 1 uses `build/x260/D` (changes all N, only N < 236 measured) against `build/x260/base`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` build `build/x260/D` against `build/x260/base` = `19058fe`).
- **Results:** fixed work at judge level, fresh seeds 9001–9012, 43 instances, 516 pairs, no invalid output: `R_STR` 0.90 − 256
  **−0.012%** (se 0.021, t −0.58); instance level −0.012% (t −0.57, 28 of 43 better). Groups: N 110 K-limited +0.028%, gen14 K = N
  −0.049%, small K = N −0.040%, v07 −0.027%.
- **Verdict:** failed (needed ≤ −0.04% with t ≤ −2.5).
- **Lessons:** the −0.047% of 260 was the winner's curse of a seven-variant screen; the true effect is within ±0.03% of zero, which
  is not worth a change.
