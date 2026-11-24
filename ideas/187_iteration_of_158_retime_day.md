# 187 – Re-time a day instead of simulating it again, plus the carried bounds of 186

- **Parent:** 158 (retime on a τ change), 186 (carried day bounds)
- **Date:** 2026-11-24

## Idea

On a τ change `retimeDays` keeps the days whose first service start does not move and simulates every other unchanged day again in full (`simulateDay`: loads, time maps, distances, matrix
reads). Only the schedule (st, dep, cumulative waiting, lateness, return time) depends on τ. Walk the day with the delay instead: the arrival time of a stop follows from the old
data (service start minus its waiting), no matrix read; once a stop's service start does not move, the rest of the day only shifts cw and key by a constant. Together with 186 (`BOUND_STOP` 0.02, carried
minima).

## Why

Profile after 179 (top of stack, r22 / t24): simulateDay under retimeDays 6% / 9%, under insertCustomer (simulateDayPart) 10% / 6%, the call bound 11% / 9%.

## Expected effect

Same decisions; local time −3 to −7% in total with 186, i.e. about +0.03 to +0.05 points. 60% that the exactness holds with a gain of at least 3%.

## Implementation notes

Exact: identity at fixed iterations against `4a079ad`, `CHECK_REBUILD` and `CHECK_FAST` builds, then fuzz and a judge probe (FIXED_ITERS 8000, same costs on all tests).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
