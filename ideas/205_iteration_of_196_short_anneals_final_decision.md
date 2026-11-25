# 205 – Short anneals then the best (N ≤ 700), decision on a large fresh sample

- **Parent:** 196 (variant s7: k 4, p 0.12, hot 0.1)
- **Date:** 2026-11-25

## Idea

The variant s7 of 196 against 193 for N ≤ 700, unchanged, on new seeds and on the instances of gen11 that 196 never used.

## Why

196 measured −0.116% (se 0.072, t −1.6) on 132 pairs, the best of 7 variants: too few pairs to tell a real 0.05–0.1% from selection. An overall mean gain of 0.22% on all tests is worth
about 0.6 points, so effects of 0.05% matter and need an error of about 0.03%.

## Expected effect

0 to −0.06% (the stage 1 value is selected). Probability of passing about 20%.

## Implementation notes

Fixed work, prototype `build/x189/b.s7` against `b.rst` (193). 49 instances (the 33 of 195 and gen11), seeds 3001–3016, 784 pairs, one run, no interim look.
Rule, fixed before the run: pooled mean ≤ −0.05% and t ≤ −2.5, gen11 alone ≤ 0, and no type worse with t ≥ 2.5. Otherwise dropped for good. If it passes: port, ASan, fuzz, code size, one probe.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
