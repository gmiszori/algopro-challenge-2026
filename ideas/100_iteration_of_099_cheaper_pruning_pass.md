# 100 – Cheaper pruning pass in the insertion scan

- **Parent:** 099
- **Date:** 2026-11-21

## Idea

Three decision-identical ways to make the per-position pruning pass of `bestInsertImpl` cheaper:

- **(a)** Store `fastRun = fastCost − lbAbs + fastExtra` per slot (+inf if infeasible), and hoist the pruning
  limit out of the position loop (recomputed only when `best` changes). `total` is then summed only for
  positions that survive.
- **(b)** Try first the day that pruned the previous position.
  - Every term of the running bound is ≥ 0, so pruning does not depend on the day order.
- **(c)** Keep an incremental sum of the bound terms of the days whose current slot is already evaluated.
  - Update it only for the days whose slot changes between positions.
  - Evaluate the unknown days only when that sum does not prune.

## Why

After 099, the body of `bestInsertImpl` (the position loop) is about 55% of the r22 time. Daily customers
(nd = Q) account for 59% (r22) and 73% (t24) of its inner steps.

## Expected effect

A few % less time, decision-identical.

## Implementation notes

- **(a)** A sentinel of 1e30 (`INF`) is not safe as the infeasible marker: `sumLB + 1e30` can stay below a
  limit of 1e30·(1 + 1e-9). A true infinity is needed.
- **(c)** Counts infeasible and later-τ slots of the current position, and needs fastRun 0 for unknown and
  infeasible slots.
- All variants: CHECK_PRUNE (REF) keeps the old loop.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (reverted before committing).
- **Results:** decision-identical on 6 tests. Local time, 10000 iterations:
  - **(a)** r22 / t24 / r19 / t18: +0.8 / +0.8 / +0.4 / +1.8%.
  - **(b)** −0.4 / −0.8 / −2.4 / −1.8%. Inner steps rose (r22 142 → 149M), fastSlot calls fell by only 0.5%:
    pruning usually needs several days, not one.
  - **(c)** +2 to +4% (with the update branch-free: +3 / +4 / +1%). On t24 it does 42% fewer inner steps and
    2% fewer fastSlot calls, but the per-position updates over all shared days cost more than they save.
- **Verdict:** failed (no variant is clearly faster).
- **Lessons:** the lazy day-by-day pass is already near the minimum. The cost lies in its unpredictable
  branches, not in redundant work; the only remaining lever would be a tighter lower bound per day.
