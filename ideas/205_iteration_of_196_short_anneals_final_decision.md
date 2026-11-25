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

- **Commit:** none (prototype `build/x189/b.s7`; plan `8cd4809`).
- **Result** (784 pairs, seeds 3001–3016, fixed work, 1568 runs, no invalid run, one look): pooled **−0.062%** (se 0.029, t −2.14); gen11 alone −0.063% (se 0.063, t −1.0, 256 pairs). Types: w11 −0.24 (t −2.3),
  z14 −0.15, s13 −0.12, w13 −0.13, s11 +0.11 (t +1.1); none worse with t ≥ 2.5.
- **Rule:** mean ≤ −0.05% met, gen11 ≤ 0 met, no type worse met, **t ≤ −2.5 not met**.
- **Verdict:** failed, a near miss; not adopted, the user is told. The stage 1 value (−0.116%) shrank to about half, as expected of a selected variant.
- **Small types** (the released code on gen10 y01–y10, 16 seeds each): the mean is 0.00–0.10% above the best of 16 seeds on nine of ten instances, y10 0.33%: nothing to gain on types 1–10 (a bias common to all seeds would not show).
- **Lessons:** with 784 pairs se is 0.029%, so 0.06% is still only about 2 se.
