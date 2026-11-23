# 176 – Ruin seeds by staleness

- **Parent:** 058 (cost-weighted ruin seeds), 167 (78–94% of the removed customers return)
- **Date:** 2026-11-24

## Idea

Every customer counts how often it was removed since its last real change (an accepted move that altered its route or its
predecessor). A ruin seed is a tournament of 2 (or 3) draws of the current rule; the one with the fewest fruitless
removals wins. Second variant: the customer that was removed longest ago wins (even coverage instead of random sampling).

## Why

19–46% of the iterations put everything back (101), and 78–94% of the removed customers return to their old route (167), so much
of the work confirms what was already confirmed. Adaptive operator weights (024) and tournaments by detour (085)
were tried; seeds by their own success history were not (the idea behind don't-look bits).

## Expected effect

−0.1 to −0.3% on compute-bound types.

## Implementation notes

Patched copy build/x176/st.cpp, base `99fe782`: `ST_MODE` 1 = fewest fruitless removals, 2 = removed longest ago; `ST_K` =
tournament size; `ST_P` = probability of the tournament. A removed customer is reset to 0 if an accepted move put it on
another route or behind another predecessor. Rule: stage 1 (seeds 301–305) only selects, a variant is adopted only with
pooled t ≤ −2 on fresh seeds.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted.
- **Stage 1** (13 instances × seeds 301–305, judge-level fixed work, pooled, positive = worse): fewest fruitless removals, tournament of 2
  +0.030% (se 0.132), of 3 +0.198% (se 0.150), of 2 with probability 0.5 +0.141% (se 0.152); removed longest ago, of 2 −0.035%
  (se 0.124), of 3 −0.048% (se 0.131).
- **Verdict:** failed (nothing near t −2; no stage 2).
- **Lessons:** a customer's success history says nothing useful about where the next ruin should go; the ruin side stays saturated.
