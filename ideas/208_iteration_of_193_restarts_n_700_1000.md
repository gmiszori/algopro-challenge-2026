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
