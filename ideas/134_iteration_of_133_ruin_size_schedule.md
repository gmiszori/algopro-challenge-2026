# 134 – Ruin-size schedule (and a racing diagnostic)

- **Parent:** 133 (RUIN_MAX 55)
- **Date:** 2026-11-22

## Idea

Let the ruin maximum go linearly from `RUIN_MAX0` at the start to `RUIN_MAX` at the end of the search (large
ruins early for exploration, small ones late for polishing).

## Why

Idea 133 showed that the ruin size still matters (40 → 55: −0.3 to −0.4%), and the urban-many types prefer 70.
Before that, a racing scheme (several short starts, continue the best) was considered: the diagnostic below
rules it out, so the ruin size is the remaining handle on the exploration phase.

## Expected effect

−0.1 to −0.3% on the large types.

## Implementation notes

`RUIN_MAX0` 0 = off (constant `RUIN_MAX`). The search fraction is kept in a global (`gFrac`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 134 (evaluated, reverted next).
- **Racing diagnostic** (`4927b64`, fixed-work, 12 seeds): correlation of the best cost at a search fraction
  with the final cost:

  | Instance | Final sd | 0.1 | 0.2 | 0.3 | 0.5 | 0.7 |
  |---|---:|---:|---:|---:|---:|---:|
  | g23 | 0.99% | −0.55 | 0.25 | 0.38 | 0.65 | 0.99 |
  | u17a | 0.67% | −0.63 | 0.11 | 0.44 | 0.29 | 0.98 |

  - Early cost does not predict the final cost (runs that are good early end worse), so racing cannot pick
    the right start.
  - The final quality is set between 30% and 70% of the search.
  - g23: the route count (11 vs 12) does not predict the cost (81.9–85.1M).
- **Stage 1** (suite, seeds 60–65, against `4927b64`):

  | Schedule | Change | t |
  |---|---:|---:|
  | 80 → 30 | −0.13% | −1.0 |
  | 75 → 45 | −0.20% | −1.3 |
  | 100 → 40 | −0.06% | −0.4 |
  | 35 → 75 | −0.03% | −0.2 |

  All within noise. Earlier stage-1 signals of this size (REL_P 0.9: −0.19%, R_REL 0.10: −0.21%) vanished at
  stage 2.
- **Verdict:** failed (no signal; not expanded).
- **Lessons:**
  - The constant ruin maximum is already near its optimum; the gain of 133 came from the level, not from its
    shape over time.
  - Also re-swept in stage 1/2 without a signal: REL_P 0.5 / 0.9, STR_ROUTES 2 / 5, ROUTE_REMOVE_MAX 25 / 60,
    RUIN_MAX 62, R_REL 0.05 / 0.10 / 0.35, route-ruin share 15% / 35%, random ruin 10%.
