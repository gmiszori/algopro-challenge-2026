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

- **Commit:** `0d25122` (code), tidy-up `f5b0bbb` (same outputs, 121 of 121); its local run is logged in `2776960`: all feasible, sum of the five
  local scores 4.8128 (222: 4.8168; one run each, noise).
- **Identity:** variant c, 242 of 242 byte-identical to `3eb3d7a` (seeds 5 and 6, as in 223); the final source 121 of 121 (seed 7).
- **Checks:** as in 223 (20 of 20, 10 of 10, fuzz 40 of 40).
- **Time:** x0.957 of 223 (10 instances, best of 3, 0.943–0.971); 222 to 224 together x0.924 (0.910–0.945). The rule is met.
- **Judge** (223 + 224, five submissions of `f5b0bbb`, 2026-11-26 00:10–00:28, `results/judge/f5b0bbb.txt`): 91.27, 91.23, 91.35, 91.14, 90.99: mean 91.196,
  sd 0.138, se 0.062 (`3eb3d7a`: 91.322, se 0.168). Difference −0.13 (se 0.18): noise; the expected gain of about +0.1 points is below what five draws
  can show. The result of the fourth draw was fetched afterwards (the first fetch timed out).
- **Verdict:** worked (exact).
- **Lessons:** returning the exact cost instead of a bound costs nothing and saves the second evaluation of the same slot; the unpredictable branches,
  not the arithmetic, were the price of this loop.
