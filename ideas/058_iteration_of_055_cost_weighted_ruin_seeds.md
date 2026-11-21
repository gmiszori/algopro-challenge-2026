# 058 – Cost-weighted ruin seeds

- **Parent:** 055
- **Date:** 2026-11-21

## Idea

With probability `RUIN_CW`, the seed of a related or string ruin is a uniform customer of a route chosen with
probability proportional to its total cost (and the whole-route ruin picks its route the same way). The rest
of the ruins keep the uniform seed.

## Why

Cost split of our solutions (`tools/route_costs.py`, run of `8f09f60`): on the mostly urban types a small rural
minority carries most of the cost.

| Test | Rural customers | Cost carried by rural customers | Rural-only routes |
|---|--:|--:|--:|
| g22 | 9% | 68% | 62% |
| g20 | 11% | 64% | 63% |
| t12 | 14% | 59% | 59% |
| g17 | 10% | 48% | 23% |
| t06 | 53% | 77% | 64% |

Uniform seeds spend ~90% of the ruins on the cheap urban part. The judge describes tests 2, 7, 10, 12, 17, 20,
22 as "mostly urban".

## Expected effect

Gains on the mostly urban types (g20, g22, t12-like), neutral on uniform rural types (t24).

## Implementation notes

`costRoute()`: prefix walk over `cur[ri].total` (O(R) per ruin, R ≤ ~30); `seedCustomer()` draws the extra
`urand()` only when `RUIN_CW > 0`, so `RUIN_CW` = 0 is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
