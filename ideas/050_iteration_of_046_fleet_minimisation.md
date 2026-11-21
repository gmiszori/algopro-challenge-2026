# 050 – Fleet minimisation: force one route out during the search

- **Parent:** 046 (code of `184b939`)
- **Date:** 2026-11-21

## Idea

At a fixed fraction `FM_AT` of the search time, empty the route with the fewest customers and reinsert its
customers into the other routes without opening a new route (SISR-style fleet minimisation: customers that do
not fit wait in a pool; iterations ruin near a pooled customer and reinsert ruined + pooled customers, most
often absent first; accept if the pool shrinks or its absence sum drops; budget `FM_BUDGET` s). If the pool
empties, the SA continues from the solution with one route fewer (the best solution so far stays the output
candidate); else the old solution is restored.

## Why

- The judge's per-test results of the same algorithm vary by up to 4–7% on tests 19, 22, 24, 16 (e.g. 22:
  0.875–0.943 over versions; 19: 0.90–0.97).
- 036: the grouped type is bimodal; the bad runs end with one route too many. Measured now (12 seeds, code of
  `184b939`): g19 ends with 11 routes in 6 runs (28.51–29.04M) and 12 routes in 6 runs (29.32–29.91M); g14
  8 routes in 3 of 12 runs. A route runs on almost every day, so one route too many costs ~Q car-days.
- The SA never removes a whole route of 70+ customers by itself once it is warm-to-cold: the forced removal
  costs +10–50% immediately (smoke test), far above what the temperature accepts.

## Expected effect

g19/g14: the 12-route (8-route) outcomes disappear, −1 to −2% mean; others neutral (the forced removal is
undone by the SA if it does not pay; the cost is the time lost in the recovery).

## Implementation notes

- Macros `FM_AT` (default 0 = off, decision-identical) and `FM_BUDGET` (0.5 s). Global `routeCap` replaces `K`
  in `reinsert`'s route-opening check (lowered during the phase).
- Smoke test g19 seeds 3/4/6/7 (default: 12, 12, 12, 12 routes, 29.91 / 29.41 / 29.63 / 29.41M), `FM_AT=0.4`:
  the greedy insertion places all customers of the smallest route in one iteration (+3–15M), the SA
  recovers: 11 routes in all four, 28.99 / 29.02 / 28.93 / 29.08M.
- Screening per CONCEPT rule 7: 5 seeds (601–605), g19, g14, g22, g20, t24, t18, g23.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `2e18702` (macros, default off), `8f09f60` (on by default: `FM_AT=0.4`, `FM_TRIAL=1.5`,
  `FM_BUDGET=0.5`).
- **Results:** without the trial rollback (`FM_AT=0.4` only), seeds 601–605: g19 −1.64% (t −2.0) but g14
  +2.37 ± 2.22% (seed 604: 7 → 6 routes forced, the SA reopened two and ended with 8). With the rollback
  (back to the old solution unless the 1.5 s trial finds a new best), paired vs the default, full speed:

| Test | Seeds | Change | t |
|------|------:|------:|------:|
| g14 | 10 | −2.14 ± 0.97% | −2.2 |
| g19 | 10 | −1.93 ± 0.70% | −2.8 |
| g20 | 10 | +0.00 ± 0.23% | +0.0 |
| g22 | 10 | −0.10 ± 0.16% | −0.6 |
| g23 | 10 | −0.19 ± 0.37% | −0.5 |
| t18 | 10 | −0.23 ± 0.41% | −0.5 |
| t24 | 10 | +0.02 ± 0.44% | +0.1 |
| pooled | 70 | −0.65 ± 0.22% | −3.0 |
| t12 / t06 / g21 / g07 / g11 (no-harm) | 5 each | −0.29 / +0.02 / −0.31 / −0.11 / +0.07% | pooled −1.3 |

  g19 route counts, seeds 1–12: before 11 ×6 / 12 ×6 (mean 29.08M); with 050 10 ×4 / 11 ×7 / 12 ×1 (mean
  28.61M). The removal itself always succeeds in one greedy iteration (+10–50% cost); the barrier is the
  cost, not feasibility. Logged run `050`: t04 2536421.96 / t06 34335916.76 / t12 25335438.35 / t18
  71410433.14 / t24 215543321.17, sum 4.6783 (first launch of the new binary: 10.31 s wall time from macOS
  launch overhead; the solver stops at 9.95 s, a rerun shows 10.04 s under load, a single run 9.96 s, and the
  judge 9.94 s). Judge (2026-11-21, `8f09f60`): **92.22** (single draw; 14 0.980, 19 0.933 bad draw, 7 0.959).
- **Verdict:** worked (grouped type −2%, no harm elsewhere).
- **Lessons:** the bimodal outcomes are route-count basins the SA cannot leave once warm-to-cold; a forced
  route removal plus the SA's recovery gets out of them, and the trial rollback limits the damage where one
  route fewer does not pay. A single judge draw cannot show a −2% effect on two tests (±1 point noise).
