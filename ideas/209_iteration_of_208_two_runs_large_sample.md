# 209 – Two runs for 700 < N ≤ 1000, decided on a large sample

- **Parent:** 208 (R 2: −0.097%, t −1.2 on 168 pairs)
- **Date:** 2026-11-25

## Idea

`RESTARTS` 2 with `RESTART_N` 1000 for 700 < N ≤ 1000 (N ≤ 700 keeps 3), unchanged, on fresh seeds and on 20 new instances (gen13).

## Why

208 could not tell −0.1% from 0. The user was shown this option ("R = 2 on a large sample, about 60 minutes") and told me to get points.

## Expected effect

0 to −0.1%; probability of passing about 15%.

## Implementation notes

Fixed work, 41 instances (gen13 p16a–p20d and the 21 of 208), seeds 3501–3532, 1312 pairs, 2624 runs, about 42 minutes, one look; the 168 pairs of 208 are not reused. gen13 rates are those of the same type.
Rule: pooled mean ≤ −0.05% and t ≤ −2.5; gen13 mean ≤ 0; t over the 41 instance means ≤ −2; no type (16–20) worse with t ≥ 2.5. If met: port, ASan, fuzz, size, five submissions (totals only). Otherwise dropped for good.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype binary `build/x189/b.n2`; plan `3c26273`).
- **Result** (1312 pairs; the run was killed by a session restart at 1853 of 2624 rows and the missing rows were run later with the same seeds and binaries; the analysis was run once, at the end): all −0.062% (se 0.026, t −2.41); gen13 −0.036% (t −1.22); older 21 instances −0.087% (t −2.08).
  Types: 16 −0.040%, 17 −0.034%, 18 −0.087% (t −2.26), 19 −0.196% (t −2.12), 20 +0.029% (t +0.72). 41 instance means: t −1.47, 25 below zero.
- **Verdict:** failed by the rule (pooled t −2.41 instead of ≤ −2.5; instance t −1.47 instead of ≤ −2). Dropped for good.
- **Lessons:** R = 2 on 700 < N ≤ 1000 is probably worth 0 to −0.1%; the effect is too uneven over the instances to be confirmed with 41 of them.
