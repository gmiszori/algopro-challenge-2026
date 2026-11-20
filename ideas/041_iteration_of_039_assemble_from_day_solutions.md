# 041 – Consistent routes assembled from per-day solutions (pre-test)

- **Parent:** 039 (code of `beef384`)
- **Date:** 2026-11-21

## Idea

Build the start solution the other way round. Today: one customer at a time into consistent routes (cheapest
insertion), then R&R. New: solve every day as its own VRP first (039: these are 4–18% cheaper and have the
right *shape*), then assemble consistent routes from them:

1. Slots = the routes of the consistent solution. Days are processed from the most cars down; each car of
   day q is matched to a distinct slot, greedily by the number of its multi-day customers already assigned to
   that slot (then by the slot's customer count in the car's area, i.e. its nearest already assigned
   customer).
2. A customer goes to the slot it was matched to most often (one-day customers: their only car).
3. The master sequence of a slot = its customers sorted by their mean service start time in the per-day
   solutions (the per-day orders are time-driven: windows 8–11 urban, 8–14 rural).
4. Repair (solver, `INIT_REPAIR`): each route is rebuilt by appending its customers in that order, skipping
   those that would make it infeasible; skipped customers get the normal cheapest insertion. Then the
   normal R&R runs from this start for the rest of the 10 s.

**This idea is only the pre-test**, offline: the per-day solutions come from 039 (10 s per day), the
assembly is a Python tool. If the R&R from the assembled start ends clearly better than the normal run
(≥ 1% on t12 or t06, mean of a few seeds), the next iteration builds it into the solver within the time
budget (fast per-day solving, which is cheap on the small and mid tests).

## Why

- 039: the per-day solutions combine urban customers (8–11) and rural tails (to 14:00) in one car; our
  consistent solutions keep far rural customers on dedicated routes that run every day with 1–3 stops
  (t12 day 18: 7 cars / 1,472 km vs 4 cars / 1,215 km).
- 040's smoke test: emptying one car-day does not create that shape; 025/033: t12 ends at 25.2–25.7M from
  every insertion start and with 10× compute (basin-bound). A start of a different shape is the cheapest
  way to test whether a better basin exists.
- Most customers of the rare-visit tests are active on one day (t12 361 of 467, t18 610 of 911), so the
  per-day assignments carry over to the consistent routes almost without conflict.

## Expected effect

Unknown (pre-test). Hope: t12 and t06 end with fewer car-days and −1 to −4% cost; t24 (350 customers active
every day) probably no gain, as the many multi-day customers conflict.

## Implementation notes

- Solver, non-EVAL: environment `INIT_REPAIR=1` together with `INIT=file`: routes are built by appending
  (skip if infeasible); customers missing from the file or skipped are inserted by cheapest insertion over
  all routes (a new route if none fits and fewer than K routes). Without `INIT_REPAIR` the old strict
  behaviour.
- `tools/assemble_days.py INPUT DAYDIR OUT`: reads 039's `dQQ.out` / `dQQ.map`, simulates each day route for
  the service start times, matches cars to slots, writes the consistent solution (τ = T; the solver
  recomputes the optimal τ in `rebuild`).
- Measure: assembled start cost (after repair), final cost after the R&R, car-days; 5 seeds; t12, t06, t18,
  t24, g19; vs the normal run with the same seeds.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `711f9be` (`INIT_REPAIR`, non-EVAL; `tools/assemble_days.py`), solver part reverted in `9125c35`.
- **Results:** t12, day solutions of 039: 7 slots; 85 of the 106 multi-day customers are in different cars on
  different days. Assembled start after repair: 8 routes, 50,473,306 (7 customers re-inserted). R&R from it
  (seed 1, 10 s): **25,273,623, 190 car-days**: the same basin as every insertion start (25.2–25.7M, 190).
  Visits of t12: 1461, of which 361 (25%) by one-day customers.
- **Verdict:** failed (the per-day shape does not survive consistency; the pre-test stopped after t12).
- **Lessons:** the day solutions owe their low car count to re-partitioning the *frequent* customers every
  day, and those make up 76% of the visits even on a "rare visits" test. Wherever a frequent customer
  sits, its route runs on most of the days, so the consistent car count is pinned by the multi-day customers.
  The consistency price of 039 is largely inherent, not a search failure. The hot SA start (temperature ∝
  start cost) also erases any start structure: start shapes are not a lever (cf. 033).
