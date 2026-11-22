# 130 – Early rejection in the recreate

- **Parent:** 003
- **Date:** 2026-11-22

## Idea

Draw the SA acceptance threshold thr = curCost − T · ln u before the recreate instead of after it, and stop
the recreate, rejecting the move, as soon as the partial cost plus a lower bound of the remaining insertions
reaches thr.

An insertion never lowers the cost (triangle inequality on d and t, lateness ≥ 0, τ never decreases), except
when an urban customer joins a rural-only day: that saves at most S0 − S1 per day. Such a day can only be one
that is rural-only after the ruin, or one where a removed rural customer is active (urban insertions never
create one). The bound counts S0 − S1 for each such day of each remaining urban customer.

## Why

At fixed work, 7–21% of all insertions happen after the move can no longer be accepted (t24 21%, r22 13.5%,
r21 12.6%, y19c 8.7%, r17 6.9%; the upper limit without the urban term is 10–22%). `bestInsertImpl` is 75–83% of
the time.

## Expected effect

The same acceptance rule (a move stopped early would end at a cost ≥ thr ≥ curCost ≥ bestCost: never
accepted, never a new best), only a different random stream. Real-time iterations +5 to +20%.

## Implementation notes

`EARLY_REJ` 0 = the old order of the random draws. `switchLB[c]` is computed once per iteration. The check is
`totalCost(cur)` (O(routes)) after each insertion.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `76a762d` (log run 130: local real tests 4.7317, one draw).
- **Results:**
  - Real time, 10 s, seed 5, iterations without / with:

    | Instance | Speedup |
    |---|---:|
    | t24 | ×1.18 |
    | r21 | ×1.10 |
    | r22 | ×1.09 |
    | r17 | ×1.08 |
    | y19c | ×1.05 |
    | t18 | ×1.04 |

  - Fixed-work, seeds 16–23 against `b17173c`, pooled (negative = better):

    | Set | Change | se | Iterations |
    |---|---:|---:|---|
    | Realistic suite | −0.00% | 0.23 | ×0.97–1.18, t24 −0.79% (t −1.9) |
    | gen6 grouped | +0.09% | 0.23 | |
    | Village set | −0.36% | 0.27 | |
    | Test-19 set | +0.11% | 0.27 | |

    All tests within |t| < 2.8 (x19d −1.37%, t −2.8; y19a +1.35%, t +2.0).
- **Judge:** 94.31 (one draw, best so far; test 20 G/X 0.965, test 25 0.982, test 18 0.998).
- **Verdict:** worked (equivalent search with 4–18% more iterations; the quality change is below the screen's
  resolution).
- **Lessons:** the SA accepts 70–80% of the moves, so few moves can be cut short. Early rejection would pay
  much more with a colder acceptance.
