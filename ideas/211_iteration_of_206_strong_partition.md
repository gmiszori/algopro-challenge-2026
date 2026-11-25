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

- **Commit:** none (prototypes `build/x189/sp5.cpp`, `spw.cpp`, `spw2.cpp`; plan `c01527a`).
- **Stage 1** (198 runs per R, seeds 3801–3806): R 3 −0.089% (se 0.011, t −8.0), R 4 −0.075%, R 6 −0.066%, R 8 −0.117%, R 10 −0.042%; against R 3 with partition: +0.013, +0.023, −0.028 (t −0.7), +0.047%. R 3 goes on, no other R replaces it.
- **Stage 2** (solver version; the settings SP_OPS 100,000,000 and SP_T 0.2 s were not in the plan, they were chosen from 24 smoke runs with seeds 3711–3712 before stage 1 was read; the time is inside the runs; seeds 3901–3916): gain inside the run −0.0670% (t −13.1), gen11 −0.0682% (t −7.8);
  direct pairs −0.051% (se 0.031), gen11 −0.072% (t −1.2); **y01–y10 direct +0.0136%** (se 0.0074) instead of at most +0.01%.
- **Verdict:** failed by the rule (the y condition), a near miss; nothing adopted. Over 210 it would be worth about 0.03% on five tests, about 0.015 points.
- **Lessons:** exact optimum of the pools (HiGHS): −0.083% on N ≤ 700 (66 pools), −0.032% on 22 larger instances (all negative), so the "0.00% on large N" of 200 was its search; a denser pool on large N has −0.040% (5 of 22 not solved), the search finds −0.007%.
  The whole thing cost about 6 CPU hours for at most 0.03 points: not worth it.
