# 122 – Feasibility test of a fast-core HGS: population against single search at 10× compute

- **Parent:** 121
- **Date:** 2026-11-22

## Idea

Before rewriting the core for an HGS (new representation, local search with ~10× cheaper moves), test its
premise: with 10× more compute, does a population with crossover beat the single search with the same 10×?

## Why

121 failed because only ~5 children fit into 10 s. A fast core would only pay if the population wins once it
has enough iterations.

## Expected effect

Population clearly better than single search at 10× (else the rewrite is not worth 2–3 days).

## Implementation notes

The 121 patch with `POP_FLEET` 0; fixed-work calibration of the test-19 set with the rate × 10
(`build/x078/cal_g19_10x.txt`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** v191, v192, v193, x19b, x19e, seeds 16–21, mean cost (M):

  | Instance | Single 1× | Single 10× | Pop 2 10× | Pop 4 10× | Pop 8 10× |
  |---|---:|---:|---:|---:|---:|
  | v191 | 29.61 | 29.08 | 28.88 | 28.99 | 29.06 |
  | v192 | 34.32 | 33.33 | 33.22 | 33.19 | 33.27 |
  | v193 | 28.01 | 27.98 | 28.18 | 28.02 | 27.89 |
  | x19b | 43.48 | 42.95 | 43.26 | 43.48 | 43.11 |
  | x19e | 32.61 | 31.56 | 31.72 | 31.54 | 31.71 |

  Pooled against single 10×: pop 2 +0.18%, pop 4 +0.11%, pop 8 +0.05% (all n.s.). Single 10× against
  single 1×: about −1.8% on this type.
- **Verdict:** failed. The HGS rewrite is not started.
- **Lessons:**
  - Even with 10× compute, the population adds nothing over the single search on the grouped type.
  - Pure speed is worth ~1.8% at 10× (~0.2 points on test 19), but our past speedups of the insertion
    (012, 103) gave only ×1.1–2.
  - The leaders' ~4% on test 19 is neither speed nor population. Something in the neighbourhood or the model
    is missing.
