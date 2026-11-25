# 220 – Ruin seeds that walk through one region

- **Parent:** 067 (matrix locality)
- **Date:** 2026-11-25

## Idea

With probability P the ruin seed is a random near neighbour of the previous seed, else chosen as now: consecutive iterations touch
the same routes and matrix rows.

## Why

The judge is memory-bound on the big tests (066); consecutive iterations now jump to unrelated places.

## Expected effect

Speed only: some percent on N >= 1000. The search itself is probably neutral.

## Implementation notes

Copy `build/x189/walk.py`, P = 0.9 and 0.98. Pre-test: time per weighted work unit (`work:` line) at `FIXED_ITERS`, one process, big
instances. Dropped if the gain is under 3% (the local L2 is large, the judge may gain more, but a judge A/B needs the user's order).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/walk.py` on `1400807`).
- **Results:** time per weighted work unit (`FIXED_ITERS` 8000, 7 instances, minimum of 3): P 0.9 x0.984, P 0.98 x0.969 (t24 x0.937, p20a x0.944, s24b x0.953,
  t18 x1.012). The search quality was not measured.
- **Verdict:** partial: the pre-test bar (3%) is met with P 0.98, but the random walk replaces the cost-weighted seeds (058). Continued as 221, which keeps
  the distribution.
- **Lessons:** the order of the ruins in space matters for the speed.
