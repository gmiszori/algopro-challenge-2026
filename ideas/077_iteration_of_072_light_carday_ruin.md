# 077 – Light car-day ruin

- **Parent:** 072 (and 040)
- **Date:** 2026-11-21

## Idea

With probability `CARDAY_P`, the ruin removes all customers of one car-day instead of the 072 mix. The car-day
is the lighter of two random (route, running day) pairs (fewer stops wins).

## Why

The g22 solution has 143 car-days with at most 7 stops (of 579). Each one costs a full fee. Emptying such a
day (moving its customers to routes that already run that day) saves the fee. The 072 operators remove customers
by distance or by sequence, so they rarely clear exactly one day of a route.

## Expected effect

g22 / g20 (urban, many windows) −0.3% or better, the other tests neutral.

## Implementation notes

The tournament picks the route and day; then it takes every customer of the route that is active on that day.
`CARDAY_P` = 0 is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `05f9504` (code), reverted in `6ab4a3c`.
- **Results:** fixed-work, judge level, seeds 16–25 against the release candidate: `CARDAY_P` 0.05 +0.08%
  (t 0.7); 0.15 −0.05% (t −0.4); per test within noise.
- **Verdict:** failed (neutral).
- **Lessons:** like 040, removing a whole car-day does not empty it for good; a customer is active on many days,
  so the move mostly reshuffles the other days of the removed customers.
