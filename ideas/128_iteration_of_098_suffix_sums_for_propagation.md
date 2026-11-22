# 128 – Suffix sums for the delay propagation

- **Parent:** 098
- **Date:** 2026-11-22

## Idea

The closed-form propagation of 098 sums w_j · max(0, x − key_j) stop by stop. When the delay reaches the end of
the day (x > cw of the last stop), the sum is x · Σw − Σ w·key plus w_j · (key_j − x) over the stops with
key_j > x, which can only be stops with lateness slack. Per day suffix data (Σw, Σw·key, min key, max key over
the slack stops, next slack stop), filled in `simulateDay`, give O(1) for the all-zero and all-positive cases and
a short loop over the slack stops otherwise. Shared helper `propSum` for `fastSlot`, `laterSlotCost` and
`lateIncrease`.

## Why

At the calibrated work weights the propagation is the largest cost: 50% of the work on r22, 44% on y19c, 31% on
t24 (25 / 16.5 / 9.3 steps per fast slot). Most propagations reach the end of the day, and 40% of their steps
are in all-zero or all-positive ranges.

## Expected effect

Decision-identical, 10–20% faster on many-window and grouped instances.

## Implementation notes

`PX` per slot in the layout of `offS` (entry L = empty suffix), `PROP_SUF` 0 = off.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (reverted before commit).
- **Results:** identical outputs (t06, t18, t24, y19c, r22, r21 at 3000 iterations). Propagation steps −25%
  (r22), −49% (y19c), −29% (t24), but user time ×0.77–0.91 with the slack-stop list and ×0.93–1.00 with only
  the two O(1) cases.
- **Verdict:** failed.
- **Lessons:** the stop-by-stop loop is a cheap streaming loop. Filling suffix data in every day simulation, and
  chasing a linked list, cost more than the saved steps.
