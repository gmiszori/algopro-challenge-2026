# 179 – Bound of the whole insertion call before the scan

- **Parent:** 145 (bound before the delay propagation), 177 (lazy rest), 010 (day lower bounds)
- **Date:** 2026-11-24

## Idea

Before `bestInsertImpl` walks the positions of a route, go through the days of c: the cheapest slot of the day without the delay
propagation (fee, distance, c's own lateness, the idea-055 extra; capacity and no-wait duration checked) replaces the day's lower
bound `lbAbs` in the running sum. Once the sum reaches the limit, no position can win and the call returns at once. The slot
loop of a day stops early when a slot is found that is close to `lbAbs` (the day cannot help much); the day then keeps `lbAbs`.
The set-up of the call (slot-cache offsets, clearing) moves behind this check.

## Why

145 looked at single positions (about 1.1×). Measured now per call (6000 iterations): the bound excludes 37–58% of the calls, and these
calls take 26–44% of the scan time, because they visit many positions. Days are independent in the bound, so no slot
counters and no merging of the days is needed, and a typical excluded call needs 1–3 days only.

## Expected effect

Same decisions, local time about −12%, i.e. about +0.1 points (2× compute ≈ +0.5); the judge decides (fixed-work probe).

## Implementation notes

Prototypes in build/x179 (not committed). A first version kept the partial minimum after the early stop, which is not a lower bound
(3 wrong exclusions in 2 million calls): after the early stop the day must keep `lbAbs`. Reusing the bounds in the slot cache
does not pay. Slots of the bound count as `W_POS` in the fixed-work clock (approximate: the calibration is older).

The bound holds at any tau: a later tau never makes a day cheaper. Without the triangle inequality the propagation may reduce the
lateness; the existing pruning has the same property.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
