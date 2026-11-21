# 091 – Route-day concentration bonus in the insertion key

- **Parent:** 055
- **Date:** 2026-11-21

## Idea

The insertion key gets a bonus of `EPS_C` · Σ over c's days of (2L + 1), where L is the route-day's current stop
count. This is the gradient of Σ L², as in route-minimisation heuristics. Long route-days are preferred, so
short ones empty out and their fees disappear. `EPS_C` = `CONC_F` · min(S0, S1) / 100; acceptance stays on the
true cost.

## Why

Fees are 45–81% of the cost, and route-days with 4–10 stops pay a full fee. 055 showed that shaping the insertion
key can pay (−0.61%).

## Expected effect

Fewer car-days on the urban and grouped types.

## Implementation notes

The bonus is position-independent per route: the route scan passes `bestDelta + bonus` as the bound. A new route
gets `EPS_C` · |days|.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** judge level, realistic suite, seeds 16–25.
  - `CONC_F` 0.05: +0.29%. r16 −0.8%, r17 −0.8%, but r20 +1.1%, r19 +1.4%.
  - `CONC_F` 0.2: +1.92%, r22 +9.8%.
  - `CONC_F` 1: +8.3%.
- **Verdict:** failed.
- **Lessons:** the bonus overrides real cost differences (distance, lateness). Fee savings are already visible
  to the exact insertion deltas.
