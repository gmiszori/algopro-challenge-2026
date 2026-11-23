# 165 – Insertion scan rewrite

- **Parent:** 158, 099 (slot caches), 095 (neighbour positions first), 145 (bound before propagation)
- **Date:** 2026-11-23

## Idea

An exact rewrite of the insertion search, from a fresh line profile (an oracle that knows the route's best cost in
advance would save 30% of the slot evaluations and 50–80% of the delay propagation):

1. The scan of a route starts at the neighbour of c that made the route a candidate (positions p0..m, then
   0..p0−1) instead of at position 0, so the bound is tight early. One scan, no second evaluation (unlike 095).
2. `fastSlot` gets the remaining budget of the position: no propagation if the distance cost alone exceeds it, and
   the propagation stops once it does. The partial value is cached as a lower bound (`FAST_LB`).
3. The day slots of a position are running byte sums (3 vector additions per customer) instead of a loop over the
   shared days; a loop over the bits only for customers on at most 3 days.
4. The own-lateness break (126) is checked only after a slot where c itself is late.
5. The slow path (later τ) starts from the fast costs as lower bounds, stops the other days' lateness sum at the
   budget, and the stops before the slot use the closed form (098).
6. Insertions and removals re-simulate only the changed part of a day (`simulateDayPart`).
7. Packed demands (`efm`) and customer records (`cust`), 32-bit arithmetic in `fastSlot`.

## Why

144: 2× compute is worth about −0.5% cost (≈ +0.6 points); no search change has helped since 139/153.

## Expected effect

Same decisions up to ties; 15–35% less time on the big tests.

## Implementation notes

Checks: `CHECK_REBUILD`, `CHECK_FAST`, `CHECK_PRUNE`. A route-day is limited to 249 stops (byte counters; M / V ≤ 156
in the tests).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
