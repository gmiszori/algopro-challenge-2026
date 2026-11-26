# 231 – Day tightness relative to the route's peak day

- **Parent:** 219 (idea C of the 2026-11-26 plan)
- **Date:** 2026-11-26

## Idea

219 prices the added time of an insertion (on days within the free allowance) by 0.5 + u, u = no-wait duration of the day with c / M.
Here u = no-wait duration of the day with c / (the route's largest no-wait duration over its days, at least that day's): the route's
peak day (the one that sizes it) is expensive, its light days are cheap, whatever their absolute length. Key only.

## Why

Mean daily stops per route are 0.65–0.83 of the peak day's: a route is sized by its peak day. Time added to a light day costs nothing
in the future, time added to the peak day constrains every later insertion.

## Expected effect

−0.1%; about 15% chance to pass.

## Implementation notes

`PEAK_REL` 1: `GRoute::peak` (mutable, −1 = unknown, reset in `setDayCost`) = max over the days of `dnw`, computed on first use in
`fastSlot`; u = (dnw + addT) / max(peak, dnw + addT) >= (dnw + addT) / M, so the old price in `callExcluded` stays a lower bound.

**Rule (fixed in advance).** As 228/229: stage 1 gen12 + gen13, seeds 2281 and 2282 (80 pairs, the shared base runs): on if the mean is
at most −0.10% with t <= −1.5. Stage 2 fresh seeds 2283–2286 on gen12, gen13, gen11, gen10 z (304 pairs, the base runs of 229): adopt if
the mean is at most −0.08% with t <= −2.0, no type worse with t >= 2.5, no invalid output.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `caee6e3` (macro `PEAK_REL`, off by default), reverted in the next commit.
- **Results:** stage 1, fixed work at judge level, gen12 + gen13, seeds 2281 and 2282, 80 pairs against the shared base runs, no invalid
  output: mean −0.015%, se 0.110, t −0.14. Per type between −0.37% (22, n 4) and +0.42% (24, n 4), nothing beyond |t| 1.1.
- **Verdict:** failed: stage 1 misses (rule −0.10% with t <= −1.5); stage 2 not run, code reverted.
- **Lessons:** tightness relative to the route's own peak day is no better than the absolute one of 219: the key family (055, 217, 219,
  228, 231) has given what it has.
