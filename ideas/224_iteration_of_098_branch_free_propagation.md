# 224 – Branch-free delay propagation

- **Parent:** 098 (closed-form delay propagation), on top of 223
- **Date:** 2026-11-26

## Idea

`fastSlot` propagates the delay through the stops after the slot with three branches per stop (absorbed, late, sum above the limit). Use one
branch (absorbed or end of the day), add `w * max(0, x - key)` without a branch and drop the check against the limit inside the loop: the result is then
the exact cost instead of a lower bound, so the slot is never evaluated twice.

## Why

Counts (8 instances, `FIXED_ITERS` 8000): about 80% of the evaluations propagate, 4–12 steps each, 1–1.8 of them late, 9–25% cut by the limit. The branches
on `key` and on the limit are the unpredictable ones; the line profile shows about 12% of the time in this loop.

## Expected effect

Identical decisions, 2–4% less time.

## Implementation notes

Prototypes `build/x189/bf.py` (a: limit checked once after the loop, b: limit checked per step, c: not checked). They were timed on top of 223 before this
file was written (10 instances, best of 2): a x0.963, b x0.972, c x0.962 (per instance 0.937–1.005). c is the shortest code.

Other prototypes of the same hour, timed and dropped: stored matrix entry per slot (x1.001, with 8 copies at once x1.03), day contexts for
`fastSlot` (x1.011), the day minima of `callExcluded` as lower bounds in the scan (day checks −1%, not timed).

**Rule (fixed in advance).** Adopted (variant c) if (a) byte-identical outputs to `3eb3d7a` on all dev instances, gen11–gen13 and the official samples
(`FIXED_ITERS` 8000, two seeds); (b) 20 of 20 `CHECK_*` runs and 10 of 10 ASan + UBSan runs clean, fuzz 40 of 40 valid (or only failures that the
release has as well); (c) time at most x0.985 of 223 on the 10 instances (best of 3), no instance slower than x1.01. Submitted together with 223, five times.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Status:** in progress
