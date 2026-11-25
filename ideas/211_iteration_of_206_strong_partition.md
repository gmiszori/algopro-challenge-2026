# 211 – Partition with a Lagrangian bound, more runs (N ≤ 700)

- **Parent:** 206 (more runs with a partition), 210 (partition inside the solver)
- **Date:** 2026-11-25

## Idea

Replace the share bound of the partition search (203, 206, 210) by smoothed subgradient duals: reduced-cost fixing, branching in reduced-cost order, limited-discrepancy depth-first search. With it, measure again how many runs R (3, 4, 6, 8, 10) the pool should come from.

## Why

A true optimum (HiGHS, build/venv, measurement tool only) was never measured before. On the pools of three runs (33 instances, seeds 3701–3702, 66 pools, all solved to optimality) it is −0.083%; the search of 203/206/210 finds −0.046% in 0.1 s (34 timeouts), the new one −0.067% in 0.1 s and
−0.081% in 0.3 s (on these 66 pools, which were also used to write it). 206 found R irrelevant with a search that hit its limit in 155 of 198 runs, so its statement on R is not safe.
On 22 larger instances (single run, seed 3701) the exact optimum is −0.032% (22 of 22 below zero; the 0.00% of 200 was the search, not the pool), but the new search finds only −0.019% in 0.1 s, about the price of the time: larger N stays without a partition.

## Expected effect

R 3: −0.06 to −0.07% before the time, −0.05% after it (five tests, about 0.03 points). R > 3: unknown, probability about 25% that it adds 0.04%.

## Implementation notes

Stage 1 (offline, `build/x189/sp5.cpp`, env DEC 0.95, 0.2 s, dual share 0.5): 33 instances of 195, seeds 3801–3806, R 3 / 4 / 6 / 8 / 10 (binaries `b.qR`), baseline = the best run of R 3 without partition. The time is charged at 0.016% (0.2 s local of 9.9 s at 0.45% per doubling).
Rule: R 3 goes on if its mean ≤ −0.05% (t ≤ −5). Another R replaces it only if it is better than R 3 with partition by ≥ 0.04% with t ≤ −2 (the best of four is a selected value, so it is confirmed on fresh seeds like any variant).
Stage 2 (solver version against `rst`, fresh seeds, the 33 and gen11, one look): for R 3 the rule of 210 (gain inside the run ≤ −0.04% with t ≤ −5, gen11 ≤ −0.03%, direct pairs not worse than +0.05%, y01–y10 not worse than +0.01%); for another R: at least 784 direct pairs, mean ≤ −0.05% and t ≤ −2.5, gen11 ≤ 0, no type worse with t ≥ 2.5.
Then port (< 100,000 bytes), ASan / UBSan, fuzz 40 of 40, time check, five submissions (totals only).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
