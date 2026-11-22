# 153 – Fleet removal: best of several routes

- **Parent:** 125 (relative-load route choice), 050 (fleet minimisation), 152
- **Date:** 2026-11-22

## Idea

The fleet-minimisation step removes one route (the lowest relative load, 125) and repairs. On the urban
many-window type the repair succeeds in one pass, at +2 to +15% cost. Try the `FM_CHOICE` (3 / 5 / 8) routes
with the lowest relative load, each repaired from the same state with an equal share of the budget, and keep the
cheapest result.

## Why

The trial (1.5 s) has to beat the pre-removal best from the repaired state. The repair cost differs a lot
between candidate routes (u20a seed 400: 89.4M, 87.7M and 99.8M for the three lowest-load routes), so a
cheaper start makes a kept trial, and a kept smaller fleet, more likely.

## Expected effect

−0.1 to −0.3% on the urban many-window and grouped types.

## Implementation notes

`FM_CHOICE` (default 1 = unchanged). Only for K = N tests (the relative-load branch).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the commit "feat: idea 153" (`FM_CHOICE` 3 default).
- **Stage 1** (suite and gen7 seeds 60–67, grouped seeds 60–63; t in brackets):

  | Variant | Suite | gen7 | Grouped |
  |---|---:|---:|---:|
  | `FM_CHOICE` 3 | −0.07% (−1.3) | −0.12% (−1.5) | −0.15% (−1.2) |
  | `FM_CHOICE` 5 | −0.04% | −0.21% (−2.9) | −0.07% |
  | `FM_CHOICE` 8 | −0.00% | −0.04% | −0.06% |

- **Stage 2** (suite and gen7 seeds 70–81, grouped seeds 64–69):

  | Variant | Suite | gen7 | Grouped |
  |---|---:|---:|---:|
  | `FM_CHOICE` 3 | −0.03% | −0.06% | −0.02% |
  | `FM_CHOICE` 5 | +0.01% | +0.02% | −0.01% |

- **Verdict:** partial (adopted). `FM_CHOICE` 3 is below zero on all three sets in both stages, about −0.06% on
  average (≈ +0.05 points); the runs are identical up to the removal at 40%, so the risk is low.
- **Lessons:** the cost of the repaired start matters for the trial; trying more routes (5, 8) splits the repair
  budget and the extra candidates are rarely better.
- **Judge** (`2776b6e`, one draw): **94.43** (previous draws 94.85, 94.53). Test 19 G/X 0.952 (before 0.974 /
  0.975), but tests 12 and 21, where `FM_CHOICE` never runs (K < N), dropped as much (0.949, 0.958): draw noise.
  Local tail check on the grouped set (210 paired runs): worse than base by more than 1.5% in 15 runs, better by
  more than 1.5% in 23; no bad tail.
