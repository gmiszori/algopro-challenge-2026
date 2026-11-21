# 086 – Shortest day first in the insertion pruning pass

- **Parent:** 070
- **Date:** 2026-11-21

## Idea

`bestInsertImpl` prunes a position as soon as the running sum of exact day costs plus the remaining lower
bounds exceeds the best. Visit the customer's days in order of increasing day length (fewest stops on the route),
so the cheap days come first. Totals of surviving positions are summed again in the original day order, so the
decisions stay bit-identical.

## Why

Insertion evaluation is the larger half of the work on the big urban tests. Earlier pruning means fewer
`fastSlot` calls.

## Expected effect

Identical decisions, 5–10% less work on g22 / t24.

## Implementation notes

A stable sort of the day indices per call; `DAY_ORDER` 0 is the old code.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (code in the scratchpad).
- **Results:** decision-identical on t06, t12, t24, g22, g19 (3000 iterations, seed 3). But the work went up:
  - positions evaluated +7% (g22) to +22% (t24);
  - fast slots +0.5 to +12%;
  - propagation steps −3% on g22, +9% on t24.
- **Verdict:** failed.
- **Lessons:**
  - The original day order prunes better. The first day's value is cached across positions (070), and a
    short day is cheap, but also tells the pass little about the total.
  - Pruning order is no lever.
