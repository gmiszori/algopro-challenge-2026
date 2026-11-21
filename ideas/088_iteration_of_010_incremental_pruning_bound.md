# 088 – Incremental pruning bound over the positions

- **Parent:** 010 (and 031, 087)
- **Date:** 2026-11-21

## Idea

In `bestInsertImpl`, keep the lower bound `run` incrementally across positions: per day of c the state of its
current slot (unknown / infeasible / later τ / known value). Moving one position updates only the days of the
previous customer, so a position is pruned in O(changed days) and slots evaluated at earlier positions tighten
the bound before new slots are computed.

## Why

On realistic instances 12–28% of the customers are daily; inserting one costs O(positions × Q) in the loop body,
which the profile shows at 42% of the time.

## Expected effect

Decision-identical, 10–20% less time on instances with daily customers.

## Implementation notes

`kOf[q]` maps a day to its index in `daysOf[c]`; totals of surviving positions are summed in day order, so the
decisions are bit-identical. Code in the scratchpad copy `u088.cpp` (not committed).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:**
  - Decision-identical on 5 tests; CHECK_PRUNE / CHECK_REBUILD clean.
  - 12000 iterations: g22 −0.8%, r22 −0.7%, r19 −2.7%, r21 −2.0%, t18 −3.7%, t24 +2.4% time.
- **Verdict:** failed (too small for the complexity, t24 slower).
- **Lessons:** the existing pruning already stops early; the body's cost is not the O(positions × days) loop.
