# 144 – Diagnostics: compute scaling, tails, cost breakdown, route cap

- **Parent:** 039 (price of consistency), 025 (compute diagnostic)
- **Date:** 2026-11-22

## Idea

Measure, before choosing between three directions (weak test types 19/20/22/23, a core-loop speed rewrite,
cutting bad tails), what each could be worth:

1. compute scaling 1× / 2× / 4× (fixed work, seeds 60–65) on the suite, gen7 and the grouped set;
2. 24-seed final-cost distributions (seeds 100–123) on the same 37 instances, with the route counts;
3. 10× / 30× runs (3 seeds) on the proxies of the weak tests (u22a, u20a, r22, r20 for 20/22; r19, y19a for
   19) and t24;
4. a cost breakdown of the solutions (`tools/breakdown.py`: fees / overtime / lateness per tariff, waiting,
   duration and load use, stops per car-day);
5. a fixed route cap during the whole search (debug-only `ROUTE_CAP` environment variable), at the
   best-mean route count of the uncapped runs and one less.

## Why

Choose the direction by its measured upside, not by hunches.

## Expected effect

None (diagnostic).

## Implementation notes

`ROUTE_CAP` exists only in non-EVAL builds (the judge build is unchanged). Scripts and raw results:
`build/x144/` (not in git).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the commit of idea 144 (`tools/breakdown.py`, `ROUTE_CAP`); release candidate `642145f`.
- **Compute scaling** (mean change against 1×):

  | Set | 2× | 4× |
  |---|---:|---:|
  | Suite | −0.47% | −0.75% |
  | gen7 | −0.43% | −0.90% |
  | Grouped | −0.55% | −0.79% |

  A 2× faster core loop is worth about −0.5% (about +0.6 points).
- **Long runs** (against the 24-seed mean at 1×):

  | Instance | 10× | 30× |
  |---|---:|---:|
  | u22a | −1.39% | −1.22% |
  | r22 | −1.03% | −2.06% |
  | u20a | −0.62% | −0.71% |
  | r20 | −0.70% | −1.03% |
  | r19 | −1.20% | −1.25% |
  | y19a | −0.89% | −1.44% |
  | t24 | −1.84% | −3.09% |

  On the urban many-window type the search plateaus 1–2% below 1×, far from the ≈ 5% gap of test 22: the gap
  is a method gap, not compute. The 30× gain there is one route less (−40 car-days, fees only; overtime,
  lateness and the rural part unchanged).
- **Cost breakdown:**
  - r22 (1×): fees 59%, overtime 39%, lateness 1.4%. The 132 rural-tariff car-days (8.9 stops, 574 km
    against D0 239 km) cost 31.6M of 56.1M. Waiting is 46% of the route time; duration/M is 0.93 on average.
  - u22a: overtime 55%; urban car-days drive 213 km (D1 89 km) with 16.6 stops and wait 5.6 h.
  - t12 (real, G/X 0.964): 8 routes of K = 11, 190 car-days; 55 rural car-days (3.9 stops, 620 km) cost 14.8M
    of 25.3M; duration/M only 0.69, waiting 44%.
- **Visit-day patterns:** real tests and our generators alike have irregular random visit days plus a block
  of daily customers; no periodic structure to exploit.
- **Tails:** sd 0.4–1.7% per instance. With the cubic score the variance itself costs almost nothing, so tails
  matter only through the mean. On the grouped type one route more costs +1.5 to +4% (y19f 12 vs 11 routes
  +3.1%, in 11 of 20 seeds); on the urban and rural types the final route count hardly matters.
- **Route cap** (12 seeds, paired with the uncapped runs):
  - Grouped, cap at the best-mean count: z19i −1.47%, x19e −0.99%, y19d −0.89%, y19f −0.76%, v192 −0.64%,
    y19c −0.62%, z19j −0.60% … x19a +0.56%, x19f +0.59%, z19k +0.78%. Mean about −0.3%, with the cap chosen
    in hindsight.
  - Urban: u22a cap 21 / 20 +0.47 / +0.60%, u20a +0.19 / +0.49%, r22 cap 16 / 15 +0.00 / +0.38%, r20
    +0.07 / +0.38%; t24 cap 27 −0.80% (10/12), cap 26 +0.51%.
- **Verdict:** diagnostic done.
  - The speed rewrite has a measured upside of about −0.5% for 2×.
  - The route count is a result of search quality, not a lever: a fixed cap helps only with a cap chosen in
    hindsight, and hurts on the urban type at 1×.
  - The weak urban type has a method gap that compute does not close. As in 039, the gap is car-days: our
    routes run on almost every day.
- **Lessons:** the remaining big lever is still 039's: routes that run only on some days (fewer light
  car-days), not more search on the same structure.
