# 213 – Half of the days in the hot phase (design check)

- **Parent:** 035 (sampled days), 083 (compute per phase)
- **Date:** 2026-11-25

## Idea

Run the first third of the search on every second day (the whole route state, not only the insertion evaluation as in 035), then switch to all days, repair and continue.

## Why

+50% iterations in any third of the run is worth about −0.3% (083); half the days should give about 1.6–1.9× speed. Estimated chance 8%.

## Expected effect

−0.3% on N > 700 if the switch costs nothing.

## Implementation notes

Two cheap checks before any code. Speed: fixed 8000 iterations on six instances and their half-day versions (stop below 1.5×). Switch: solve the half-day instance for a full run, evaluate its routes on all days (share of infeasible routes, cost of the feasible ones). No threshold for the second check was fixed in advance.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`build/x189/halfdays.py`, `half.sh`). The plan was written down together with the result.
- **Speed** (user time incl. startup): 0.67 → 0.43, 0.92 → 0.61, 0.97 → 0.60, 1.12 → 0.78, 1.11 → 0.61, 0.44 → 0.29 s: 1.4–1.8×, more in the search itself.
- **Switch:** infeasible routes on all days r16 1 of 17, r17 3 of 13, r20 1 of 13, r22 5 of 14, s24b 5 of 17, q23b 2 of 11; 5–37% of the customers have no sampled day (they cost nothing on the half-day instance, so they are placed anywhere).
  On r20 the 12 feasible routes alone cost 43.2M, the full solution 40.8M.
- **Verdict:** failed (not implemented). The switch would lose more than the speed gives; a solved half-day instance is a harder test than a hot one, so this is not a proof.
- **Lessons:** a few minutes of CPU; sparse customers make any day sample a different problem.
