# 137 – Day-aware related ruin, gated by an instance measure

- **Parent:** 018 (day-aware relatedness; g23 −1.2% at both speeds, other tests noise)
- **Date:** 2026-11-22

## Idea

Second neighbour list `nbrDay[i]`: the NBR nearest customers that share an active day with i. The related ruin
uses it with probability `dayRelP = DAYREL_F × (share of the pairs (i, nbr[i]) without a common day)`, so the
switch follows the instance: rare visits → mostly day neighbours; frequent visits → geographic neighbours.

## Why

018's only steady effect was on the rural rare-visit type (g23 −1.2%), but it cost iterations elsewhere. A
general measure instead of a fixed probability should keep the gain on types 12, 18 and 23 without the cost on
the others. Test 23 is one of our three largest gaps to the field (G/X 0.973 vs 0.993).

## Expected effect

−0.5 to −1% on the rare-visit types, neutral elsewhere.

## Implementation notes

`DAYREL_F` 0 = off. The extra random draw happens only when `dayRelP` > 0.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 137 (evaluated, reverted next).
- **Measure:**

  | Instance | Neighbour pairs without a common day |
  |---|---:|
  | t12 | 0.79 |
  | t18 | 0.75 |
  | g23 | 0.81 |
  | t24 | 0.26 |
  | t06 | 0.38 |
  | r19 | 0.42 |
  | u17a | 0.39 |

  It is far from 0 on frequent-visit types too, so every type is affected.
- **Stage 1** (seeds 60–65, against `3e85b12`):

  | Test | Measure ×1 | Measure ×2 |
  |---|---:|---:|
  | g23 | −0.29% (se 0.63) | +0.48% |
  | t12 | +0.03% | −0.23% |
  | t18 | +0.22% | +0.27% |
  | Pooled, rare-visit set | −0.04% | +0.11% |
  | Pooled, suite | +0.06% | +0.03% |

  The day-aware ruin costs 10–15% of the iterations on the rare-visit tests.
- **Verdict:** failed (the g23 gain of 018 does not reproduce at the current speed).
- **Lessons:** at today's iteration rate the geographic related ruin is as good as the day-aware one, even
  with rare visits.
