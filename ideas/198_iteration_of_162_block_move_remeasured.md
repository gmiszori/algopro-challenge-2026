# 198 – Cluster block move, measured again

- **Parent:** 162 (cluster block move)
- **Date:** 2026-11-24

## Idea

The block move of 162 (`29c3335`) on the code of 193: with a small probability an iteration moves a tight cluster as a unit.

## Why

162 was dropped after a judge A/B with se 0.18 (−0.04 points), when 4 to 6 tests were at the cap and could not gain. The local smoke test of 162 had few seeds and mixed signs (g19, g21, t12 −0.4 to −0.6%, t24 +0.9%).

## Expected effect

−0.05 to −0.15% on the grouped and scattered types; may hurt rural frequent.

## Implementation notes

Variants: b02 (`BLOCK_P` 0.02), b05 (0.05). All 55 development instances (the 33 of 195 against 193, the 22 of the large set of 196 against the single run), seeds 2301–2306 (330 pairs). Rule, fixed before the run: the best variant goes on if mean
≤ −0.08% and t ≤ −2 over all instances; an N-range limit is not chosen from the same data. Confirmation on gen11 and a new large set (gen12) with seeds 2401+: t ≤ −2 pooled, no type worse with t ≥ 2. The code has 1.6 KB left to the 100 KB limit,
so code size is checked.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/bl.cpp`; `BLOCK_P` 0 gives the cost and iteration count of 193 on the smoke run; plan `33c8ab7`).
- **Development set** (55 instances, seeds 2301–2306, 330 pairs): b05 −0.005% (se 0.050, t −0.1), b02 +0.012% (se 0.047, t +0.2). Worse on u22 (+0.45, t +4.5; b02 +0.80, t +3.1); the gains (r16 −0.56, z13 −0.22, q23 −0.34) are within the noise.
- **Verdict:** failed; no confirmation run. 162 is confirmed as neutral, the cap on the judge did not hide a gain.
- **Lessons:** the old local signs (g19, g21, t12 −0.4 to −0.6%) were seed noise.
