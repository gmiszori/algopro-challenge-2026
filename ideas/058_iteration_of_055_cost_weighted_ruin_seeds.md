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

- **Commit:** `bf094cc` (`RUIN_CW` 0.8 on, with `SLACK_F` 1).
- **Results:** fixed-work, paired vs base (`SLACK_F` 0, `RUIN_CW` 0):
  - `RUIN_CW` 0.8 alone: ~0 pooled.
  - with `SLACK_F` 1, seeds 11–15: pooled −0.84%, but t24 +1.24% (t 2.8).
  - with `SLACK_F` 1, fresh seeds 16–25: pooled −0.81% (t −5.0) vs `SLACK_F` 1 alone −0.61% (t −3.1);
    g22 −1.07% (t −3.7), g21 −1.21% (t −3.4), g17 −3.80%, t24 −0.43%, worst test t18 +0.25% (t 0.5).
  - seeds 11–25 vs the same with `FM_AT2` (062): equal within noise. No-harm t04/t06/t12/g01 (seeds 11–20):
    pooled +0.04% (t 0.7).
  - Judge of `bf094cc`: 91.94; of `9af89f4` (same plus 10.0 s): 92.41.
- **Verdict:** worked together with `SLACK_F` (small, ~−0.2% on top); the t24 harm of seeds 11–15 did not
  repeat on fresh seeds.
- **Lessons:** the rural minority is where the cost is, and seeds there pay mainly on the urban-many types
  (g21, g22); the first 5-seed screen was misleading on t24: confirm on fresh seeds before dropping.
