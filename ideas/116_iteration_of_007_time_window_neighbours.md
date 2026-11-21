# 116 – Space-time neighbour ranking

- **Parent:** 007
- **Date:** 2026-11-21

## Idea

Rank the neighbours by `d(i,j) + d(j,i) + TWK · min(inc(i,j), inc(j,i))`, where `inc(x,y)` is the waiting
(weight 0.2) plus the lateness of serving `y` after `x` at their window bounds (Vidal et al. 2013).

## Why

Tests 20 and 22 ("many individual windows") lose 0.14–0.17 points on average against the best teams. On the
generated r22, car-days wait 5.6 h of 12.1 h on average; candidate routes by distance only may ignore
whether the windows fit.

## Expected effect

Better on many-window instances, neutral on standard windows (mostly overlapping, term ≈ 0).

## Implementation notes

`TWK` metres per second, 0 = off (output identical to the release, checked).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, r20, r22, w20, w22, seeds 16–23: `TWK` 10 +0.29%, 30 +0.15% (r22 +0.99 / +0.54%),
  iterations ×0.84–0.95 (less local neighbours, worse cache use).
- **Verdict:** failed.
- **Lessons:** 6× compute gives r22 only −1.2%, so the gap on 20 / 22 is structural, not speed. Averaged
  over submissions, the gap on 20 / 22 is 0.14–0.17 points; the largest sure gap is test 19 (0.43).
