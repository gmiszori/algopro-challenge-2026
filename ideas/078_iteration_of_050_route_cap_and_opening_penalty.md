# 078 – Route cap and route opening penalty

- **Parent:** 050 (and 062)
- **Date:** 2026-11-21

## Idea

Two ways to stop the search from inflating the fleet:

1. Route cap: a new route may be opened only while the current solution has fewer than (routes of the best
   solution + `CAP_SLACK`) routes (`CAP_SLACK2`: a separate slack after the 050 trial).
2. Opening penalty: the singleton cost of a new route also pays
   `OPEN_PEN` × min(S0, S1) × (Q − days of the customer). This is the fee of the days the new route does not
   run yet but will, once it fills up.

## Why

On the leaderboard (2026-11-21) test 19 (grouped) is our largest gap: us 3.41, the top three 3.75–3.91,
about 0.4 points. On g19 the construction already reaches 10 routes, but the SA inflates the fleet to 12
between 15% and 40% of the time. The 050 attempt then brings it back to 11 only. Every g19 route runs every day,
and fees are 84% of the cost, so one route is ~4.6%. At 10× compute the result is even worse (12 routes,
+6%): more iterations at a high temperature mean more inflation.

## Expected effect

g19 −1% or better, the other tests neutral.

## Implementation notes

`routeCap` is set before each iteration from `bestOut.size()`. The penalty is added in `reinsert` where the
singleton cost is compared with the best insertion. Off by default (`CAP_SLACK` −1, `OPEN_PEN` 0).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `0664b09` (code, default off), reverted in `6a0c397`.
- **Results:** fixed-work, judge level, against the release candidate (`build/x070/sr25`); change% > 0 is
  worse:
  - `CAP_SLACK` 0: +0.77% pooled (t 5.3, seeds 16–25):
    - g19 −1.27% (mean 27.98M vs 28.42M, 9 of 10 seeds better);
    - g22 +3.5% and g20 +2.6%: the cap freezes the fleet at the first best's size (g22 14 routes vs 17).
  - `CAP_SLACK` 1: seeds 16–25 −0.07% (g19 −0.93%, t −2.6), but seeds 26–35 +0.18% (g19 **+0.85%**).
    Over 20 seeds +0.05%: noise.
  - `CAP_SLACK2` 0 (cap only after the 050 trial): neutral (g19 −0.02%).
  - `OPEN_PEN` 0.1 / 0.25 / 0.5 / 1.0: pooled +0.08 / −0.01 / +0.08 / +0.08%. 0.25 / 0.5 over 20 seeds:
    g19 −0.38 / −0.70%, g07 −0.16 / −0.30%, g22 +0.60 / +0.98% (t 2.2 / 2.8), t18 +0.20 / +0.36%.
- **Verdict:** failed.
- **Lessons:**
  - The fleet size is a trade-off between the types: the grouped type wants fewer routes than the SA settles
    on, while the urban types need the fleet to grow from the construction's count.
  - Neither rule tells the two apart. The route density (car-days / (routes × Q)) does not either: g14 (0.91)
    loses with the cap like g22 (0.85); only g19 and t24 are at 1.0.
  - g19 seed means over 10 seeds move by ±0.9% between seed sets. A grouped-type result needs 20+ seeds.
