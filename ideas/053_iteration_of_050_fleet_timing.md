# 053 – Fleet minimisation: timing and frequent kicks

- **Parent:** 050 (code of `8f09f60`)
- **Date:** 2026-11-22

## Idea

Two cheap variants of 050's timing: (a) the attempt at 25% instead of 40% of the search (more warm time to
recover); (b) on the converged mid-size tests, attempts every 10% from 20% to 85% (a converged run wastes
its remaining time, so kicks with rollback are nearly free).

## Why

- t06/g07 seed spreads are only 0.3–0.5%: converged; judge tests 6–10 still lose ~1.3 points.

## Expected effect

(a) neutral to −0.3%; (b) −0.3 to −1% on t06/g07/g11 if a kick finds a better basin.

## Implementation notes

- (a) `FM_AT=0.25`, seeds 631–635 on g19, g14, g22, g20, t24. (b) `FM_AT=0.2 FM_STEP=0.1 FM_LAST=0.85`
  (repeat macro of 051), seeds 621–625 on t06, g07, t12, g11, g01.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (uncommitted macros, discarded).
- **Results:** (a) vs 050: g14 +0.80 ± 1.51%, g19 −0.38 ± 0.88%, g20 −0.15 ± 0.44%, g22 +0.54 ± 0.73%, t24
  +0.35 ± 0.21% (t +1.7); pooled +0.23 ± 0.37%. (b) vs 050: g01 0.00%, g07 −0.03 ± 0.06%, g11 +0.33 ± 0.18%
  (t +1.8), t06 −0.01 ± 0.18%, t12 +0.14 ± 0.13%; pooled +0.09 ± 0.06%.
- **Verdict:** failed (both stopped after 5 seeds for futility).
- **Lessons:** the mid-size tests sit in one deep basin that route-removal kicks do not leave; 40% stays.
