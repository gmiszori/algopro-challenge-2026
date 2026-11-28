# 251 – The route partition also for 700 < N ≤ 1000

- **Parent:** 210 / 211 (partition of the runs' routes, N ≤ 700), 225 (two runs for 700 < N ≤ 1000, no partition)
- **Date:** 2026-11-28

## Idea

For N ≤ 700 the routes of the runs' new bests (after `SP_FROM` of a run) are pooled, and at the end an exact partition (Lagrangian
bound + discrepancy search, `SP_T` 0.2 s reserved) picks the cheapest set of routes covering every customer once. 700 < N ≤ 1000 runs two
searches (225) but has no partition. `SP_N` 1000 extends it there (`SpSet` becomes `bitset<1001>`); nothing changes for other N.

## Why

The partition gave −0.04 to −0.08% for N ≤ 700 (210, 211), and was never tried on the two-run group because it came before 225. Types
16–20 (the hidden set's group 4) are where we trail on 19 and 20 and lead on 17 and 18.

## Expected effect

Types 16–20 −0.02 to −0.06% (the reserved 0.2 s cost about +0.01%). Rule, fixed in advance:

- **Stage 1:** `SP_N` 1000 against the release, fixed work at judge level, gen12 k16–k20 a/b, gen13 p16–p20 a–d, t18; seeds
  7001–7006 (186 pairs). Goes on if pooled ≤ −0.02% with t ≤ −1.5.
- **Stage 2:** seeds 7011–7016. Adopt if pooled ≤ −0.02% with t ≤ −2.0 and no type worse than +0.1% with t ≥ 2; also check memory and
  time on N 1000, Q 40 (judge build, 8 copies at once).
- **Judge:** head to head, 20 + 20 alternating with the release (totals only), release last unless the new mean is at least the
  release's.

## Implementation notes

Three uses of `RESTART_N` in the partition become `SP_N` (default `RESTART_N`, i.e. the release); scratch build `build/x240/sp.cpp`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/sp.cpp`, `sp1000`).
- **Results:** stage 1, fixed work at judge level, 186 pairs, no invalid output: pooled **−0.070%** (se 0.052, t −1.34). By type:
  k16 −0.28, k17 −0.20, k18 +0.17, k19 +0.11, k20 −0.18, p16 −0.10, p17 ±0, p18 −0.08, p19 −0.27, p20 +0.08, t18 +0.05%.
- **Verdict:** failed (near miss): the mean is as expected, the t misses (−1.34 against ≤ −1.5).
- **Lessons:** an effect of 0.07% needs about 400 pairs; 252 measures the same change on a fresh, larger sample.
