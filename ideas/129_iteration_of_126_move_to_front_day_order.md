# 129 – Move-to-front day order in the pruning pass

- **Parent:** 126 (086 tried a fixed shortest-day-first order)
- **Date:** 2026-11-22

## Idea

The fast path of `bestInsertImpl` evaluates c's days in a fixed order until the running lower bound reaches the
limit. The day that pruned (or ruled out) the previous position moves to the front of the order. Every day's
term is ≥ 0, so whether a position is pruned does not depend on the order. The exact total of a position that
survives is summed again in the original day order, so the decisions stay bit-identical.

## Why

r22: 4.6 day evaluations per position, 75–83% of the time in `bestInsertImpl` on all big types.

## Expected effect

Decision-identical; fewer day evaluations and fast slots.

## Implementation notes

`ord[]` per call, `DAY_MTF` 0 = off.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `b17173c` (no separate run; judged together with 130).
- **Results:**
  - Identity: `FIXED_ITERS` 15000, t04–t24 seeds 1–3, r20 / r22 / r21 / r25 / y19c seed 1: 20 / 20 identical.
  - Day evaluations −7% (r22), −10% (y19c), −14% (t24); fast slots −5 to −9%.
  - User time for 3000 iterations ×0.99–1.04 (t24 ×1.04, r21 / r17 / r25 ×1.03).
  - Side check: c's exact own lateness as a per-position bound would prune only 5–10% of the positions (not
    built).
- **Verdict:** worked (very small, exact).
- **Lessons:** pruning usually needs several days of small increases; no single day rules a position out.
