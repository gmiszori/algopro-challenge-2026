# 221 – Ruin seeds in spatially sorted batches

- **Parent:** 220 (walking seed), 067 (matrix locality)
- **Date:** 2026-11-25

## Idea

Draw SB ruin seeds with the present distribution, sort them by the (renumbered, nearest-neighbour) customer index, alternately up and
down, and use them in this order. The whole-route ruin takes the route of the next seed. Consecutive iterations touch the same routes and
matrix rows; the distribution of the seeds is unchanged (only slightly stale), only their order is different.

## Why

220: the walking seed was 3.2% faster per work unit, but it changes the distribution. The judge is memory-bound on the big tests (066, 067).

Timing before this plan (7 instances, `FIXED_ITERS` 8000, time per weighted work unit): alone x1.002 / x0.985 / x0.968 for SB 32 / 128 / 512; with 8
copies at once (smaller cache share) x0.978 / x0.958 / x0.926.

## Expected effect

Speed 3–10% on the big tests, search neutral: about −0.05% (about +0.1 points).

## Implementation notes

Prototype `build/x189/sb.py` on `1400807`, SB 0 = the present code.

**Rule (fixed in advance).** Speed credit of a variant = 0.4% · log2(1 / x), x = geometric mean of the time ratio with 8 copies (7 instances, as
above). Stage 1: fixed work, 55 development instances, seeds 71 and 72, SB 128, 512, 2048 against 0 (110 pairs each, 440 runs). The variant with the lowest
(mean − credit) goes on if its mean (without the credit) is at most +0.10%. Stage 2: 111 instances (55 and gen11–gen13), fresh seeds 73–78, 666 pairs: passes if
the mean is at most +0.03%, mean − credit at most −0.03%, no type is worse with t >= 2.5, no new invalid output. Then code, checks, ASan, fuzz 40,
`run_all.sh`, five submissions.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/sb.py` on `1400807`).
- **Stage 1** (440 runs, 110 pairs per variant, seeds 71 and 72, no invalid output), cost against SB 0 at fixed work:

  | SB | mean | small | large | credit | mean − credit |
  |---|---|---|---|---|---|
  | 128 | +0.216% (se 0.111, t +1.9) | +0.237% | +0.184% | 0.025% | +0.191% |
  | 512 | +0.169% (se 0.098, t +1.7) | +0.026% | +0.384% | 0.044% | +0.125% |
  | 2048 | +0.312% (se 0.089, t +3.5) | +0.224% | +0.444% | not timed | – |

  The variant with the lowest (mean − credit) is 512; its mean is above +0.10%.
- **Verdict:** failed at stage 1; dropped, not in code.
- **Lessons:** the order of the seeds matters although their distribution is the same: consecutive ruins in neighbouring places cost about
  0.2–0.3% at fixed work, more than the 3–10% speed brings (0.02–0.04%). The seeds stay independent.
