# 131 – Decomposition re-solve of the rural routes

- **Parent:** 109 (and 108 / 127: the basin is fixed early)
- **Date:** 2026-11-22

## Idea

Route costs are independent of each other, so any group of routes is a separate instance. At `DEC_AT` of the
search, the customers of the routes with a rural share ≥ 10% are solved again from scratch: a sub-instance
(renumbered customers, own matrix, own neighbour lists), the insertion starts and a full ruin and recreate with
fleet minimisation, for `DEC_B` of the search time. The result replaces those routes if it is cheaper. Only for
K ≥ N and when the group holds 20–80% of the customers. The globals of the instance and of the search are swapped
with a `World` struct, so the existing code runs unchanged on the sub-instance.

## Why

r19 seed 22 (judge-level compute) ends at 37.83M against 33.2–33.7M for the other seeds, with the same route
count. One rural cluster (71 customers) is served by three routes instead of one. The bad basin is visible at 5%
of the search (41.2M vs 37.5M), and both seeds start from the same construction.

Offline, on the six rural / mixed routes of that solution (505 customers, current 28.87M):
- a fresh solve gives 24.18–24.48M (10 s local), 24.62–24.88M (1/5 of the judge-level compute), and 24.44–28.53M
  (1/10);
- a warm start from the current routes stays at 28.39–28.82M.

## Expected effect

Rescues the bad basins of the grouped type (test 19: our judge draws 0.904–0.975, best in the field 0.993).

## Implementation notes

`DEC_AT` 0 = off. No nested decomposition (`decDepth`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `2ad332c` (code, `DEC_AT` 0.65 / `DEC_B` 0.10), reverted in `b99d180`.
- **Results:**
  - Offline, 32 judge-level runs (r14, r19 seeds 16–23, y19a–f / z19g–h seeds 16–17): the fresh sub-solve at 1/5
    of the compute beats the *final* group in 5 / 32 runs. Large only on r19 seed 22 (+11.2% of the total);
    otherwise ≤ 0.5%.
  - Offline, three-route groups of final solutions (fresh solve at 1/20 of the compute): t24 gains 0.17% of the
    total in 6 of 9 groups (one group 327k), but the 9 sub-solves cost 45% of the time; r17 and r22 are mostly
    worse.
  - In-process fixed-work screens against `76a762d` (+ code, `DEC_AT` 0), seeds 16–23 (negative = better):

    | `DEC_AT` / `DEC_B` | Grouped (21) | Other sets |
    |---|---:|---|
    | 0.3 / 0.12 | +0.13% | suite −0.03%; v191–3 −0.65 to −1.74%; y19e +1.55% (t 2.6), z19h +1.41% |
    | 0.15 / 0.08 (6-test subset) | −0.00% | r19 −1.23% |
    | 0.3 / 0.06 (6-test subset) | +0.12% | |
    | 0.5 / 0.10 | −0.07% | r14 / r16 / r17 / r19 −0.36%, r19 −1.65% (seed 22 rescued) |
    | 0.5 / 0.15 | −0.13% | −0.34% |
    | 0.65 / 0.10 | −0.12% (t −1.7) | −0.22% (t −1.5), no test worse |

  - Fresh seeds 24–31, 0.65 / 0.10:
    - grouped −0.04% (t −1.0), but y19d +0.28% (t 4.3) and y19e +0.27% (t 3.0) from the time cost;
    - r14 / r16 / r19 −0.33% (r14 −1.04%);
    - village set −0.11% (t −1.5).
- **Verdict:** failed (neutral; not adopted).
- **Lessons:**
  - A fresh solve escapes a bad basin that a warm restart keeps.
  - At a share of the time the search can afford, the fresh solve rarely beats the converged routes, and
    catastrophic basins are rare locally (1 in ~24 grouped runs). The time cost on the other runs cancels the
    rescues.
  - Small route groups gain almost nothing: the R&R optima are locally optimal for three-route subsets too.
