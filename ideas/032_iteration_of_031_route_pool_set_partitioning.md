# 032 – Route pool + set partitioning (pre-test with an offline MIP)

- **Parent:** 031
- **Date:** 2026-11-20

## Idea

A route's cost depends only on its own sequence (optimal τ, sum over the days), so a solution is a set
partition of the customers into at most K routes and the cost is additive over routes. Every route that the
R&R accepts goes into a pool. A set-partitioning problem (SP) over the pool — minimum total cost, every
customer exactly once, at most K routes — recombines routes from different moments of the search, which the
single R&R trajectory cannot. Its solution restarts or continues the R&R.

**This idea is only the pre-test of the potential:** dump the pool of one full run and solve the SP exactly
offline (HiGHS, scratch virtualenv, not part of the submission). Only if the SP optimum is clearly below the
run's best (≥ 0.5% on at least two of t12, t18, t24, g21, g22) is an in-solver SP heuristic worth building
(next iteration: Lagrangian / greedy SP heuristic in C++, called periodically).

## Why

- 028 failed because OX on giant tours destroys routes; the SP keeps whole routes and only chooses among them.
- In the VRP literature, route-pool SP recombination (ILS-SP, HGS+SP) gives consistent gains; our cost is
  exactly additive over routes, the ideal case.
- t12/t18 are basin-bound (025): a recombination is a structural move the loop does not have.

## Expected effect

Pre-test: SP optimum vs best of the run, per test. Unknown (that is the question); the decision rule above.

## Implementation notes

- Non-EVAL only: environment variable `POOL_DUMP=file`. On every accepted R&R iteration, each touched or new
  non-empty route (its sequence and `total`) is added to a hash set of sequences; at the end the pool is
  written as lines `cost m c1 … cm`. The decisions of the run are unchanged.
- Offline `tools/sp_pool.py INPUT POOL` (HiGHS MIP, time limit): minimise Σ cost·x, each customer covered
  exactly once, Σ x ≤ K. Report the pool size, the LP bound, the MIP value, the run's best, and the gap.
- Runs at `SLOW=1`, seed 1 (and 2), t12, t18, t24, g21, g22.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `39ca7b3` (`POOL_DUMP`, non-EVAL; `tools/sp_pool.py`), solver part reverted in `50e397a`.
- **Results:** pools of one full run each (seed 1, full speed): t12 211k routes, t18 192k, g21 98k, t24 58k,
  g22 35k. Exact SP with HiGHS 1.16 (1 thread):
  - t24: optimum over the pool 213,947,470 vs the run's best 214,011,970: **−0.030%** (36 s, 28 routes).
  - t18: no feasible solution and no bound in 400 s (192k columns); t12/g21/g22 stopped unfinished.
  - Bugs on the way: an unbounded separate LP ran 25 min; a matrix without its own dimensions was treated
    as empty (objective 0); `setSolution` (warm start) makes highspy 1.16 report "Optimal" with objective 0.
- **Verdict:** failed (no potential: the recombination of one trajectory's routes is worth 0.03% on t24, and
  an exact SP is intractable on the K-limited pools).
- **Lessons:** the routes of a single SA trajectory form one basin; set partitioning over them finds almost
  nothing the SA did not. Smoke-test offline tools on a tiny case and check the value against a known
  solution before launching long runs.
