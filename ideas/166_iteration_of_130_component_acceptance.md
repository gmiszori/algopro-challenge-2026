# 166 – Component-wise acceptance

- **Parent:** 130 (early rejection), 139 (threshold accepting)
- **Date:** 2026-11-23

## Idea

A ruin and recreate move is split into its independent parts: two routes belong to the same part if a removed
customer moved from one to the other. Route costs are independent, so each part is a move of its own with its own
cost change. Instead of accepting or rejecting the whole move, accept per part:
- `CMP` 1 (rescue): a rejected move keeps its improving parts;
- `CMP` 2 (per part): every part is accepted on its own against the threshold `ACC_C` · T.
The other parts are undone (sequence backup and rebuild, as in 059). The early rejection (130) is switched off.

## Why

Diagnosis on judge-level runs (t24, g19, u22a, g23, seed 1): 7–31% of the moves have at least two parts that change
the cost. In the last quarter of the search 1.2–4.8% of all moves are rejected although one part improves (mean gain
0.4–0.6 T), next to 11–16% improving accepted moves; 1–6% more are accepted with a worsening part on board.

## Expected effect

About 20% more improving moves late in the search on the big types; pooled −0.2% or better on the fixed-work screen,
minus the lost early rejection (iterations ×1.04–1.18 in 130).

## Implementation notes

Union-find over the routes of `cur` with (old route, new route) of every removed customer; old totals saved before
the ruin. A partial acceptance that would exceed the route cap is undone completely. `CMP` 0 = old behaviour.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** the commit adding this file (code, `CMP` 0 by default), reverted in the next commit.
- **Checks:** `CMP` 0 gives the same cost as the base `b0fb84a` on g19, t24, u22a (seed 1); every screen run feasible.
- **Results** (fixed work, judge level, 13 instances × seeds 1–4, paired with the base; positive = worse): `CMP` 1
  pooled +0.06% (se 0.16, t 0.4), `CMP` 2 pooled +0.06% (se 0.13, t 0.4). Best rows m16a −0.30% (se 0.10, `CMP` 2),
  u22a −0.40% (se 0.23, `CMP` 1); worst r19 +0.67% (se 0.28, `CMP` 2). No judge submission.
- **Verdict:** failed (neutral, dropped after the first screen).
- **Lessons:** the lost improving parts are real (1–5% of the moves late in the search), but keeping them does not
  change the final cost; presumably the search finds them again, and the lost early rejection costs iterations
  (neither was measured separately).
