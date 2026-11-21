# 056 – Car-day minimisation with a no-new-car-day repair

- **Parent:** 050 (and the failed 040)
- **Date:** 2026-11-21

## Idea

A second kick of the 050 kind, aimed at car-days instead of routes: at `CD_AT` of the search time, remove the
customers of the `CD_COUNT` lightest car-days (route, day) with the fewest stops from their routes, then
repair with the 050 pool loop under two rules: no new route, and no insertion that makes a route run on a day
on which it does not run yet (`noNewCarDay`). If the pool empties, the solution has at least `CD_COUNT` car-days
fewer; the same trial rollback as 050 (`FM_TRIAL`) undoes it unless a new best follows.

## Why

039: the price of consistency (4–14%) is almost entirely car-days, and G lies between our cost and the per-day
optimum. 040 ruined single light car-days but plain reinsertion put the customers back where they were (no car-day
ever disappeared for good). The new part is the rule that forbids re-creating a car-day during the repair, plus
the pool with absence counters that worked for whole routes in 050 (grouped types −2%).

## Expected effect

Fewer car-days at the end on t12/t18/g22-like types (light car-days: t12 26, g22 61 with ≤ 3 stops), a cost
drop on some of them, no harm thanks to the rollback.

## Implementation notes

- 050's loop is factored out into `repairPool(U, endTime, tag)`; `fleetMin` and the new `carDayMin` call it.
- `bestInsertImpl` returns INF at once if `noNewCarDay` and c has a day on which the route does not run.
- Car-day choice: sort (stops, random) over all running car-days, take the first `CD_COUNT`; remove every
  customer of those car-days from its route (all its days), `compact`, `routeCap` = live routes.
- Scheduling: the kick runs after the 050 trial is over (`!fmTrial`), with the same trial variables.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `7c16d8e` (code kept, `CD_AT` = 0 = off).
- **Results:** fixed-work screen (057), `CD_AT` = 0.6, `CD_COUNT` = 3, seeds 11–15, paired vs base:
  g07 −0.09%, g11 −0.22% (t −2.0), g14 −0.36%, g17 +0.19%, g19 +0.06%, g20 −0.09%, g21 +0.08% (t 3.0),
  g22 +0.14%, g23 0.00%, t18 +0.05%, t24 +0.16%; pooled −0.01% (t −0.2).
  Debug runs: the repair always empties the pool in 1 iteration, but by forcing the customers into routes that
  already run on their days at any cost: g22 76.9M → 293.0M right after the kick, g17 40.9M → 48.1M; the
  trial rollback then keeps it because the SA finds a new best within 1.5 s from there.
- **Verdict:** failed (neutral).
- **Lessons:** the pool repair of 050 has no cost guard: "no new car-day" is trivially satisfiable by terrible
  insertions (a far rural customer as a detour of an urban route), so the kick is just a big random
  perturbation. A useful version would need a cost-aware acceptance (e.g. accept a car-day removal only if
  the cost rises less than the saved fee); not pursued.
