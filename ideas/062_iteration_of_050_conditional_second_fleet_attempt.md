# 062 – Conditional second fleet-minimisation attempt

- **Parent:** 050 (and 051)
- **Date:** 2026-11-21

## Idea

A second 050 attempt at `FM_AT2` (0.7) of the search time, but only if the first attempt was kept by its trial
(new best within `FM_TRIAL`). Same trial rollback.

## Why

Judge draws of test 19 (grouped) are bimodal for us: G/X 0.97 in a good draw, 0.92–0.93 in three draws today,
while the best team reaches 0.99. Locally (g19, fixed-work seeds 11 and 14 of the base) the bad basin has
11 routes / 374 car-days (29.02M), the good one 10 routes / 340 car-days (27.82M): every route runs every day,
so one route is ~1.6M of fees (4.6%). The 050 attempt removes exactly one route; when the SA still has 12 at
40% it ends with 11. 051 (three unconditional attempts) was rejected on the pooled number but gave g19 −0.6%,
t24 −0.5%, and its lesson suggested exactly this trigger.

## Expected effect

Fewer bad-basin outcomes on the grouped types (g14, g19), neutral elsewhere (no second attempt when the first
was undone).

## Implementation notes

`fmKept` is set when the 050 trial ends; the second kick reuses the 050 branch (`kick = 1`) and the trial
variables; `fm2Done` prevents more attempts. `FM_AT2` = 0 is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `bf094cc` (code kept, `FM_AT2` = 0 = off).
- **Results:** fixed-work, seeds 11–25, `FM_AT2` 0.7 on top of the release candidate (`SLACK_F` 1,
  `RUIN_CW` 0.8); candidate minus 062: g14 +0.77% (t 1.6, 062 better), g17 −0.81% (t −2.8, 062 worse),
  g22 −0.24% (t −2.2, 062 worse), g19 −0.29%, pooled −0.03% (t −0.4).
- **Verdict:** failed (neutral).
- **Lessons:** the second removal helps the grouped type a little but costs search time where routes are
  not the issue; the bad g19 basin (11 vs 10 routes) is not fixed by more attempts late in the search.
