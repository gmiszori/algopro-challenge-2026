# 208 – Restarts for 700 < N ≤ 1000

- **Parent:** 193 (three runs for N ≤ 700), 192 (restarts by type)
- **Date:** 2026-11-25

## Idea

Two or three runs (best kept) also for 700 < N ≤ 1000.

## Why

The bound 700 of 193 was fixed on types 11–15. The types 16–20 (N 790–1000) lie just above it; 192 measured type 18 (−0.086%) but pooled the others with the large types, which lose (+0.2 to +0.3%).

## Expected effect

About 0 to +0.2% on 16, 17, 19, 20; type 18 perhaps −0.1%. Probability of passing about 10%.

## Implementation notes

`RESTARTS` 2 / 3 with `RESTART_N` 1000 against the released code, fixed work, 21 instances (gen2 r16 r17 r19 r20, gen7 m16a u17a u17b u20a, gen8 q18a–c, gen12 k16–k20), seeds 3401–3408, 504 runs.
Rule: groups all / K-limited (type 18) / 16 / 17 / 19 / 20 for each R (12 comparisons): a group goes on if its mean ≤ −0.10% and t ≤ −2.5. Confirmation then on new instances and seeds: mean ≤ −0.05%, t ≤ −2.5. A rule based on a type only if it is
described by N, K and Q of the input.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (builds of the released source with `RESTART_N` 1000 and `RESTARTS` 2 / 3; plan `7ee4c98`).
- **Result** (21 instances × seeds 3401–3408, 504 runs, 168 pairs per R): R 2 all −0.097% (se 0.084, t −1.16), types 16 −0.09 (t −0.4), 17 +0.01, 18 −0.04 (t −0.7), 19 −0.36 (t −1.1), 20 −0.12 (t −1.1);
  R 3 all +0.092% (t +1.1), type 17 +0.40 (t +1.9), type 20 +0.28 (t +2.6), type 18 −0.07 (t −1.0).
- **Rule:** no group has mean ≤ −0.10% and t ≤ −2.5: failed. (R 2 on all misses the mean bar by 0.003% and the t bar by far.)
- **Verdict:** failed, nothing adopted; three runs hurt types 17 and 20, two runs are not distinguishable from one.
- **Lessons:** the sign of R 2 differs between the sets (gen12 mostly below zero, gen2 / gen7 mostly above): too noisy at 168 pairs for effects of 0.1%.
- **Propagation loop** (side measurement, `FIXED_ITERS` 6000): mean length 5–9 steps, 60–90% of the steps add no lateness, 68–89% of the propagations reach the end of the day on most instances (36% on r22); the O(1) shortcut was measured in 047 and 135 (0 to 1–2% time), not repeated.
