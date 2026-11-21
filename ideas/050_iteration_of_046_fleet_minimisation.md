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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
