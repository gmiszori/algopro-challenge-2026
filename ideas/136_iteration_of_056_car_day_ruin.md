# 136 – Sparse car-day ruin

- **Parent:** 056 (car-day minimisation as a kick, without a cost guard)
- **Date:** 2026-11-22

## Idea

A new ruin operator inside the normal acceptance (which acts as the cost guard 056 lacked): with probability
`R_DAY`, pick the route-day with the fewest stops among `DAY_TOUR` random (route, day) pairs, remove its
customers (optionally filled up to the ruin size with related customers), and let the recreate move them into
cars that already run that day, saving the car-day fee.

## Why

The fixed fee per car-day is the largest cost block, and a route-day with one or two stops pays the whole fee
for them. None of the existing operators (related, strings, random, whole route) targets such days. The user
asked for new directions that nobody else may have found.

## Expected effect

−0.1 to −0.5% on the frequent-visit and urban types.

## Implementation notes

`R_DAY` 0 = off. The car-day branch draws its own random numbers only when on.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 136 (evaluated, reverted next).
- **Stage 1** (suite, fixed-work, seeds 60–65, against `ff2e756`):

  | Variant | Change | t |
  |---|---:|---:|
  | `R_DAY` 0.10 | −0.05% | −0.4 |
  | `R_DAY` 0.10, no fill | −0.03% | −0.2 |
  | `R_DAY` 0.10, tournament 3 | −0.08% | −0.5 |
  | `R_DAY` 0.25 | +0.07% | +0.5 |

- **Verdict:** failed (no signal).
- **Lessons:** the existing operators already find the sparse car-days (route ruin weighted by cost, strings);
  targeting them explicitly adds nothing.
