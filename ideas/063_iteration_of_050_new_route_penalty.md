# 063 – Price for opening a route in the recreate

- **Parent:** 050
- **Date:** 2026-11-21

## Idea

In the search's `reinsert`, a new route is opened only if `singletonCost(c) + NR_PEN · min(S0, S1) · Q` is below
the best insertion (a route still opens when nothing is feasible).

## Why

Our results vary a lot between runs on the judge (per-test sd 0.1–0.25 points); the best draw per test sums to
94.50 (leader 94.68), the mean draw to 91.38. On t24 (fixed-work seeds 31–38) the bad runs (215.8M, 218.2M) have
29–30 routes and 1131–1134 car-days, the good ones (209.4M, 209.8M) 27–28 routes and 1017–1056 car-days: the fee
difference is the whole gap. The cost difference is decided by 20–25% of the search (correlation of the
best-so-far with the final cost: t24 0.95 at 25%, t18 0.92 at 10%, g22 0.79 at 25%). A new route is opened
myopically (cheaper than one insertion) and then runs every day.

## Expected effect

Fewer bad-basin runs on t24 and the grouped types.

## Implementation notes

Global `newRoutePen`, set at the start of `ruinAndRecreate`; construction and the fleet repair are unaffected.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (knob removed in the cleanup `217fec4`; the change is the one line described above).
- **Results:** fixed-work, seeds 11–15, vs the release candidate: `NR_PEN` 0.2 / 0.5 / 1.0: g22 +0.8 / +1.2 /
  +2.4% (t up to 5.5), g23 +0.6 / +1.8 / +3.0% (t up to 7.0), t24 +0.3 / −0.7 / −0.8%.
- **Verdict:** failed.
- **Lessons:** the rural parts of the urban and rural types need their extra routes; a flat price on routes
  hurts them more than it helps t24.
