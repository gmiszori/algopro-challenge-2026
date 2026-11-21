# 119 – Fleet minimisation: several tries, earlier or second attempts

- **Parent:** 093
- **Date:** 2026-11-21

## Idea

Fleet minimisation removes the smallest route. Try the `FM_TRY` smallest routes instead and keep the cheapest
repaired result; optionally a second attempt at `FM_AT2` if the trial is undone, or the attempt earlier.

## Why

On the grouped instances (test-19 type) our mean is 2–6% above our best-known solution (v191 5.7%, x19e 4.3%,
w19 3.6%), while the real tests t06 / t18 are within 0.04 / 0.66%. Best v191 (28.02M) has 9 routes, typical
runs 10 (29.2–30.5M); every route runs every day, so one route fewer is 34 car-days (~4%). On every seed the
fleet minimisation does remove the route (pool empty after one iteration), but the result costs 37–87M and the
1.5 s trial cannot get below the 10-route best, so it is undone. In the good run it cost 36.3M and recovered.

## Expected effect

More runs keep 9 routes on the grouped type.

## Implementation notes

`FM_TRY` 1 is decision-identical. Each try gets an equal share of the remaining budget.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, seeds 16–23, test-19 set: `FM_TRY` 4 −0.01%, 10 −0.09%; village set 4 +0.13%,
  10 −0.09%. `FM_AT` 0.25 −0.08% (village +0.18%), `FM_TRIAL` 3 +0.09%, both +0.05%; `FM_TRY` 10 with
  `FM_AT` 0.2 −0.06%, plus `FM_AT2` 0.4 +0.04%, `FM_AT2` 0.6 −0.09% (`FM_TRY` 1: +0.04%). All n.s.
- **Verdict:** failed.
- **Lessons:** with the best of 10 tries (seed 16: 39.3M) the 9-route search stalls at 31.2M, worse than the
  10-route 29.7M: the 9-route basin depends on the structure before the removal, not on the repair.
