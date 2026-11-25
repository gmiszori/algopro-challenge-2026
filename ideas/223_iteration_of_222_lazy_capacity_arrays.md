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

- **Commit:** `7d2c4cb` (code); with 224 and the tidy-up in `f5b0bbb` (local run logged in `2776960`).
- **Identity:** 242 of 242 byte-identical to `3eb3d7a` (121 instances: gen2, gen8–gen13, the official samples; `FIXED_ITERS` 8000, seeds 5 and 6).
- **Checks** (on `f5b0bbb`, with 224): `CHECK_*` 20 of 20 clean, ASan + UBSan 10 of 10 clean, fuzz (seeds 22400–22439) 40 of 40 valid; the longest
  10.01 s with 4 runs at once is a small instance whose search ends at 9.78 s alone (three runs). 97,647 bytes.
- **Time:** x0.966 of 222 (10 instances, best of 3, 0.955–0.975); with 8 copies at once x0.951. The rule (x0.985, none above x1.01) is met.
- **Judge:** submitted together with 224, see there.
- **Verdict:** worked (exact).
- **Lessons:** a bound that is cheap to keep (the sum of max(e, f) of a day) can make whole arrays unnecessary: 75–97% of the car-days never need them.
