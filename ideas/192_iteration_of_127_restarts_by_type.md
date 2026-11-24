# 192 – Best of R short runs where compute is not the limit

- **Parent:** 127 / 037 / 149 (restarts: lost on compute-bound types), 191 (seed spread of the uncovered types)
- **Date:** 2026-11-24

## Idea

On instances with many iterations per customer the search ends early in a basin (fleet size, grouping); R independent annealings of length 1/R with the best kept are then better than one long one. On the
compute-bound types (urban, many windows) the long run is better, so R must depend on the instance.

## Why

Emulation (fixed work, judge level, 35 instances, 12 full runs against 12 pairs of half runs and 8 triples of third runs): best of 3 thirds: gen8 (rare visits) −0.226% (se 0.080), gen9 s11 −0.13, s13 −0.35, s15 −0.13, s24 −0.41
(se 0.13–0.26 each), gen2 +0.295 (se 0.089), gen7 +0.199 (se 0.095); all 35: −0.044 (se 0.049). The groups were chosen after seeing the data: this is a hypothesis.

## Expected effect

About −0.2% on 7–10 of the 25 tests (12, 18, 23, 13, 15, 24, 11), that is +0.1–0.2 points; nothing or a small loss elsewhere if the rule is right.

## Implementation notes

Step 1 (exploration): R = 1, 2, 3, 4, 6 on the gen8, gen9, r14, m16a instances with seeds 1201+, expected best of R from a pool of runs (exact order statistics). Step 2: choose R and the rule of the instance
choice from instance features (visits, N, ...) and describe them here by a new iteration file. Step 3 (confirmation): an implementation in the search, fresh instances of every type (new generator seeds) and fresh run
seeds, rule t ≤ −2 pooled and no type group worse with t ≥ 2, before any adoption; fuzz; the source must stay below 100 KB.
The fleet minimisation budgets are scaled with the segment length. Nothing is chosen from judge results.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (emulation with the work clock running R times faster; seeds 901+ / 1201+).
- **First look** (35 instances, 12 full runs against halves and thirds): best of 3 thirds gen8 −0.226 (se 0.080), gen9 s11 −0.13, s13 −0.35, s15 −0.13, s24 −0.41, gen2 +0.295, gen7 +0.199, all −0.044 (se 0.049).
- **Second look** (23 instances, 24 to 60 runs per R on fresh seeds, expected best of R): R 3: types 12 −0.499, 11 −0.300, 13 −0.238, 23 −0.134, 18 −0.086, 15 −0.050, r14 +0.036, 24 **+0.296**; R 6 is worse on 24 (+0.741).
- **Verdict:** partial: no rule by iteration count (q23b loses with 102k iterations, the 24-like types lose), but small N gains: 193.
- **Corrections of the plan:** 037 also measured t12 and t18 (no visible effect), so restarts were not tested on compute-bound types only; the s24 value of the first look was noise.
- **Lessons:** the second look on fresh seeds reversed the largest group effect of the first (s24).
