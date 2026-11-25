# 223 – Lazy capacity arrays

- **Parent:** 222 (closed-form retime), with 045/046/214 (route state)
- **Date:** 2026-11-25

## Idea

Per car-day the state keeps three load arrays (`loadAfter`, `preMax`, `sufMax`) up to date in every insertion and removal. They are needed only if
the capacity can bind. The load is at any time at most the sum of max(e, f) over the day's stops. Keep this sum (`mx`) per car-day; if
`mx` + (largest max(e, f) of any customer on that day) is at most C, no insertion can violate the capacity and the arrays are neither read nor kept
(they are computed once when the day crosses the limit).

## Why

Line profile (t24): the loops that update these arrays in `insertDay` / `removeDay` take about 6–8% of the time. Share of car-days where
the arrays are not needed (15 instances, after 4000 iterations, with the weaker bound sum e + sum f): 75–97%. Less memory is touched as well (judge: memory-bound).

## Expected effect

Identical decisions, 3–6% less time.

## Implementation notes

`Day.mx`, `maxX[q]`, `capFree()`, `capArrays()`; `insertDay`, `removeDay`, `simulateDay`, `fastSlot`, `callExcluded`, `checkRebuild` adapted.

**Rule (fixed in advance).** Adopted if (a) byte-identical outputs to `3eb3d7a` on all dev instances, gen11–gen13 and the official samples (`FIXED_ITERS`
8000, two seeds); (b) 20 of 20 `CHECK_*` runs and 10 of 10 ASan + UBSan runs clean, fuzz 40 of 40 valid (or only failures that the release has as
well); (c) time at most x0.985 on the 10 instances of 222 (best of 3), no instance slower than x1.01. Then five submissions.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Status:** in progress
