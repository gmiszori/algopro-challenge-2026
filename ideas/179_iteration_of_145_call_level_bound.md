# 179 – Bound of the whole insertion call before the scan

- **Parent:** 145 (bound before the delay propagation), 177 (lazy rest), 010 (day lower bounds)
- **Date:** 2026-11-24

## Idea

Before `bestInsertImpl` walks the positions of a route, go through the days of c: the cheapest slot of the day without the delay
propagation (fee, distance, c's own lateness, the idea-055 extra; capacity and no-wait duration checked) replaces the day's lower
bound `lbAbs` in the running sum. Once the sum reaches the limit, no position can win and the call returns at once. The slot
loop of a day stops early when a slot is found that is close to `lbAbs` (the day cannot help much); the day then keeps `lbAbs`.
The set-up of the call (slot-cache offsets, clearing) moves behind this check.

## Why

145 looked at single positions (about 1.1×). Measured now per call (6000 iterations): the bound excludes 37–58% of the calls, and these
calls take 26–44% of the scan time, because they visit many positions. Days are independent in the bound, so no slot
counters and no merging of the days is needed, and a typical excluded call needs 1–3 days only.

## Expected effect

Same decisions, local time about −12%, i.e. about +0.1 points (2× compute ≈ +0.5); the judge decides (fixed-work probe).

## Implementation notes

Prototypes in build/x179 (not committed). A first version kept the partial minimum after the early stop, which is not a lower bound
(3 wrong exclusions in 2 million calls): after the early stop the day must keep `lbAbs`. Reusing the bounds in the slot cache
does not pay. Slots of the bound count as `W_POS` in the fixed-work clock (approximate: the calibration is older).

The bound holds at any tau: a later tau never makes a day cheaper. Without the triangle inequality the propagation may reduce the
lateness; the existing pruning has the same property.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `80942e2` (kept); judge probes `d5c3d64` (old code) and `a4d24fc` (new code), submission `4a079ad` (same code as `80942e2`).
- **Identity:** outputs (md5) equal to `7b30c97` at `FIXED_ITERS` 8000 on 114 of 114 runs (57 instances × seeds 1, 2);
  `CHECK_PRUNE`, `CHECK_FAST` + `CHECK_REBUILD` and `_GLIBCXX_ASSERTIONS` builds clean on 10 instances each.
- **Time, local** (user time at `FIXED_ITERS` 12000, real seeds, 6 instances × 2 seeds): 0.844. The first prototype gave 0.872 on 6
  instances that were not used for the choice of the variant.
- **Judge probes** (`FIXED_ITERS` 8000, 2026-11-24): the same cost on all 26 tests; time ratio 0.808 on tests 6–25, 0.774 after
  subtracting 0.15 s start-up (0.65–0.96, faster on 20 of 20).
- **Fuzz** (`tools/fuzz.sh 40 1790 4`): 39 of 40 feasible; f1808 (N 802, K 20) is infeasible with the code of `7b30c97` too (2 of 2 runs).
- **Local 10 s runs** (wall clock, 8 instances × 6 paired seeds, against `7b30c97`): iterations ×1.16–1.32, cost +0.04% (se 0.14); per
  instance −0.42% … +0.62% (u22a −0.38% t −3.8, r16 +0.62% t 2.4). Expected from the compute curve: about −0.15%; not resolved.
- **Local run** (`4a079ad`, results/log.csv, one draw): sum 4.773 (t04 0.969, t06 0.941, t12 0.863, t18 1.000, t24 1.000), all feasible;
  178 had 4.796.
- **Judge submission:** 94.31 (one draw, max time 9.905 s, all tests feasible). Below the 94.94 mean of 177 (five draws): at sd ≈ 0.3 a
  draw 0.6 low is unlikely but not impossible; with identical decisions per iteration there is no mechanism for a loss. Not resolved.
- **Judge, more draws (2026-11-24):** five further submissions 94.77, 94.57, 94.65, 94.81, 95.09 (mean 94.78).
- **Judge A/B against `59c6ccb`** (fresh interleaved draws; planned 7 pairs, cut to 5 by the user after about 4 pairs were visible; higher mean stays):
  `4a079ad` 94.99, 95.28, 94.79, 94.94, 94.78 (mean 94.956), `59c6ccb` 94.44, 95.10, 95.15, 94.91, 94.85 (mean 94.890): difference
  +0.07 (se 0.16). Over all draws up to the end of the A/B: `4a079ad` 94.82 (11 draws), `59c6ccb` 94.92 (10 draws). No significant difference either way.
  `4a079ad` stayed by the rule; one more submission of it 95.04.
- **A/B extended by 3 pairs** (user's order after the 5-pair result was known; rule fixed before the new draws: higher mean of all 8 pairs):
  `4a079ad` 94.81, 94.89, 94.91, `59c6ccb` 95.00, 95.12, 94.89. All 8 pairs: 94.924 (sd 0.16) against 94.933 (sd 0.23), difference
  −0.009 (se 0.099, permutation p 0.94): by the rule `59c6ccb` is ahead, by a margin without meaning. All draws: 94.84 (15) and 94.94 (13).
  The expected +0.18 is about 1.9 se from the measured difference.
- **Decision identity in the judge build** (`EVAL`, `FIXED_ITERS` 8000): `59c6ccb` and `4a079ad` equal on 10 of 10 instances.
- **Verdict:** worked as an exact speed-up (judge ×0.77 at fixed work); the gain in points is not measured yet.
- **Lessons:** 145 counted single positions; excluding whole calls by independent day minima is the larger saving. An early stop must
  keep the old lower bound. `EVAL` builds ignore `SEED`: use builds without it for seed comparisons (an earlier "4 seeds" timing in
  this session was four repeats of one run).
