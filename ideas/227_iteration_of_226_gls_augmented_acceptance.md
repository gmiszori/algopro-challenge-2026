# 227 – Guided local search with acceptance on the augmented cost

- **Parent:** 226
- **Date:** 2026-11-26

## Idea

226 plus the second half of a real GLS: the threshold acceptance compares the augmented cost (exact cost +
λ · penalty count of the solution's day arcs) instead of the exact cost. The best solution is still chosen by the
exact cost. The penalty change of a move is computed from the routes it touches (their penalty count before the
ruin, `touch`, and after the recreate, plus new routes); the early rejection (130) uses the threshold plus
λ · the current penalty count, a valid bound because the change is at least minus that count.

## Why

226 failed because the exact acceptance rejected the moves the penalties steered. With the penalties in the
objective, the search can stay in a solution that is worse in the exact cost but avoids the penalized arcs,
which is how GLS leaves a basin.

## Expected effect

Fail-fast smoke only (decided with the user: one quick look, drop at no signal): 8 instances (r22, u22a, u20a,
r20, r19, k22a, p17a, w12a), seeds 5301–5302, `GLS_A` 0.05 and 0.2 against the release. Continue to a screen only
if one strength is better on the pooled mean with t ≤ −2 and on the urban many-window instances.

## Implementation notes

- `routePen(r)`: penalty count over the day arcs of route r (only customers with penalized out-arcs are looked up).
- `glsCur` is recomputed in every `glsUpdate` (every 16 iterations) and moved by the accepted moves; fleet
  minimisation, stall reset and squeeze change `cur` outside the moves, so the bound can be stale for up to 16
  iterations (heuristic only; the acceptance itself uses the exact change of the move).
- `GLS_A` 0 is the release exactly (r22 seed 5301: 55,381,913.82 both).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x226/g2.cpp`).
- **Smoke** (16 pairs per strength): `GLS_A` 0.05 +0.034% (t +0.27), 0.2 +0.076% (t +0.56). Urban many-window:
  r22 +0.20 / +0.61%, r20 −0.01 / +0.28%, u20a +0.10 / −0.22%, u22a −0.41 / −0.36%. The mechanism acts: at 0.2
  the penalty term is 2.66% of the cost at the end of the r22 run, 62% of the moves accepted.
- **Verdict:** failed (no signal at the smoke, no screen run).
- **Lessons:** neither steering the recreate (226) nor accepting on the augmented cost (227) moves the plateau
  of the urban many-window type: escaping long arcs is not what that type needs. Together with 144, 159 and 188:
  the gap on tests 20 / 22 is not a basin our neighbourhoods can leave by penalties or compute.
