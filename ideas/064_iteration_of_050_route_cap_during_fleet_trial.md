# 064 – No new route during the fleet-minimisation trial

- **Parent:** 050
- **Date:** 2026-11-21

## Idea

After the 050 attempt empties a route, the search may not open a route during the 1.5 s trial (`FM_CAP` 1), or
for the rest of the search if the trial is kept (`FM_CAP` 2); a 3 s trial as a variant.

## Why

Debug traces of t24 (seeds 35, 38): the forced repair raises the cost from 217M to 235M, and during the trial the
search opens routes again (back to 29–30), so the trial never tests R − 1 routes. Only seed 34 (+0.9M jump) keeps
28 routes, and it is the best run.

## Expected effect

The trial works with R − 1 routes; t24 bad runs end with 28 instead of 29–30 routes and lower cost.

## Implementation notes

`routeCap = liveRoutes()` when `fleetMin` succeeds, back to K when the trial ends (undone or `FM_CAP` 1).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (knob removed in the cleanup `217fec4`).
- **Results:** smoke test, t24 fixed-work seeds 35 and 38: the runs keep 28 routes (car-days 1134 → 1092,
  fees −4.1M) but km rises by 3.8M: cost 215.78M → 215.87M / 215.54M (3 s trial), 218.15M → 218.04M / 218.12M.
- **Verdict:** failed (not screened further).
- **Lessons:** the bad basin is not the route count itself but the grouping of the customers: with the same 28
  routes the good run has 1056 car-days and 107.5M km, the bad one 1092 and 112.2M. The grouping is decided
  early, in the hot phase (see 065).
