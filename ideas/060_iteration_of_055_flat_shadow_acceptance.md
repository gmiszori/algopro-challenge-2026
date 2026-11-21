# 060 – Shadow price of flat time in the SA acceptance

- **Parent:** 055
- **Date:** 2026-11-21

## Idea

The SA accepts on `cost + LAM_A · Σ` (no-wait duration of every car-day within its free allowance), LAM_A =
`SA_FLAT` · min(S0, S1) / M. The best solution is still chosen by the true cost.

## Why

055 showed that the recreate profits from seeing time where the distance cost is flat (`SLACK_F`). The SA
acceptance is still blind there: cost-neutral moves are a random walk. With the shadow price the search drifts
towards compact car-days, which leaves room for consolidation later.

## Expected effect

On top of `SLACK_F` = 1: further gains on g17-like types (car-days under the allowance), neutral elsewhere.

## Implementation notes

`flatSum()` is O(R · Q) per iteration (R ≤ ~30, Q ≤ 40, negligible). `curAug` is kept next to `curCost` and
recomputed wherever `curCost` is set outside the acceptance (fleet minimisation and its rollback). With
`SA_FLAT` = 0, `augmented(c)` = c: decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `bf094cc` (code kept, `SA_FLAT` = 0 = off).
- **Results:** fixed-work, seeds 11–15, pooled vs `SLACK_F` 1: `SA_FLAT` 0.3 +0.38% (t 2.5), 1.0 +0.61%
  (t 5.1).
- **Verdict:** failed (harmful).
- **Lessons:** the acceptance must stay on the true cost; a shadow price there makes the SA accept real cost
  increases for compactness that is never cashed in.
