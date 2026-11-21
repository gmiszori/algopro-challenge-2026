# 048 – More recreate orders (farthest / closest to the depot first)

- **Parent:** 046 (code of `184b939`)
- **Date:** 2026-11-21

## Idea

The recreate reinserts the removed customers in one of two orders (random, or most active days first, 50/50).
SISR (Christiaens & Vanden Berghe) draws from random, demand, far-from-depot and close-to-depot orders. Add
"farthest from the depot first" and "closest first" (by d(0, c) + d(c, 0)); the four orders are drawn with equal
probability (`RC_ORDERS=4`).

## Why

- Diversity of recreate orders is cheap (a sort of ≤ 40 customers) and changes which structures the greedy
  insertion builds: far customers first seed the route shapes, close ones first fill the depot area.
- Weak judge tests (17, 20, 22: big, urban) are compute-bound; better quality per iteration helps as much
  as more iterations.

## Expected effect

−0.3 to −1% on the big tests if the orders add useful diversity; neutral otherwise.

## Implementation notes

- Macro `RC_ORDERS` (default 2 = today, decision-identical: the default keeps the old `urand() < 0.5` draw).
- Screening per CONCEPT rule 7: 5 seeds (601–605) on g22, g20, t24, t18, g23, g19, paired vs default.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `71c924e` (macro, default decision-identical: `same.sh` 18/18), reverted afterwards.
- **Results:** screen seeds 601–605, full speed, paired vs the default (change of the cost, mean ± se, t,
  iteration ratio):

| Test | Change | t | Iterations |
|------|------:|------:|------:|
| g19_mixed_grouped | -1.05 ± 0.74% | -1.4 | ×1.02 |
| g20_urban_many | +0.62 ± 0.60% | +1.0 | ×1.01 |
| g22_urban_many | +1.49 ± 0.49% | +3.0 | ×0.85 |
| g23_rural_rare | +1.02 ± 1.34% | +0.8 | ×0.96 |
| t18_budapest | +0.26 ± 0.48% | +0.5 | ×1.00 |
| t24_kecskemet | +0.83 ± 0.66% | +1.3 | ×0.99 |
| pooled | +0.53 ± 0.32% | +1.6 |  |

- **Verdict:** failed (stopped for harm after the 5-seed screen: g22 +1.5%, t = +3.0).
- **Lessons:** the far/close orders are worse than random / most-days-first on the urban many-window type and cost 15% of
  the iterations there (far-first insertions build longer routes first). The two existing orders stay.
