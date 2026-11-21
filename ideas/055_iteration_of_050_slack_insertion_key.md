# 055 – Slack-aware insertion key (shadow price of time and free distance)

- **Parent:** 050
- **Date:** 2026-11-21

## Idea

The recreate chooses the insertion position (and whether to open a new route) by a key instead of the pure cost
change: key = Δcost + Σ over c's days of `extra`, where

- `extra` = LAM · (added no-wait duration of the day, s) + SLACK_D · P_k · (added distance that stays inside the
  free allowance Dfree_k of the day);
- LAM = SLACK_W · min(S0, S1) / M (≈ 1 per second at SLACK_W = 1 on every local test).

The SA acceptance, the best solution and the reported cost stay exact. Only the recreate's choices see the
time and the free distance a customer uses up. SLACK_W = SLACK_D = 0 is decision-identical to 050.

## Why

Analysis of the urban generated types (run of `8f09f60`, seed 12345):

- g17 (urban, N 825): 698 of 825 customers share the window 8–11 h; lateness costs a median w = 23 / s
  (≈ 83k per hour, more than an urban car-day of 47k), so the car count is set by how many stops fit into the
  morning window. But 478 of 514 car-days are below Dfree and duration never binds: every lateness-free
  position costs exactly Δ = 0, and `bestInsertImpl` keeps the first one (`delta < best`). Neither the
  recreate nor the SA can tell compact routes from wasteful ones until a later customer is late or does not
  fit. Unused allowance 2.8M (6.7% of X).
- g20 / g22 (urban, many windows): 5–6 h waiting per car-day, a third of the car-days are duration-bound:
  time runs out before the cost reacts.
- Gap map: the urban judge tests 17, 20, 22 are our weakest relative to the field (3.3%, 1.6%, 5%).

This is SISR's "slack induction" applied to the objective's flat regions: the recreate should keep scarce
time and free distance for the customers that come later.

## Expected effect

g17 −2% or more at a small weight; no test worse with t ≥ 2. Small iteration loss (the extra term weakens
the pruning a little).

## Implementation notes

- `fastSlot` gets an output `double &extra` (computed after the cost; ≥ 0 because of the triangle inequality
  of t and d, so adding it to the pruning sum `run` keeps a valid lower bound).
- `bestInsertImpl`: per (day, slot) cell `fastExtra[idx]`; the fast path adds Σ extra to `delta` only when a
  weight is on (identical floating point when off); the slow path adds `fastExtra[idx]` (τ-independent) to
  `total` and `run`.
- Singleton key: `singletonCost(c)` (memo, used by `reinsert`) and `construct`'s new-route test add
  `singletonExtra(c)` = |days(c)| · (LAM · (t0c + V + tc0) + SLACK_D · P_t · min(d0c + dc0, Dfree_t)).
- Checks: `FIXED_ITERS` `cmp` identity with weights 0 (t06, t12, t24); `CHECK_FAST` + `CHECK_PRUNE` with
  weights on (g17, g22, t18): no abort.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `7c16d8e` (knobs), `74f932b` (`SLACK_W` 0.3 on), `577d9ae` (`SLACK_F` 1 on, `SLACK_W` 0).
- **Results:** fixed-work screens (057), paired vs base, pooled over the 11 screen tests:
  - `SLACK_W` 0.3: g17 −1.7 to −1.9% but t24 worse (t > 2); judge 92.09 / 92.29 (base `8f09f60` 92.22):
    tests 17, 21, 22 −1.7 to −1.9% cost, test 24 +2.4%.
  - `SLACK_F` 1 (time term only on days within the free allowance), seeds 11–15: pooled −0.68% (t −3.8),
    g17 −2.49%, g14 −2.10%, t18 −1.27%, g21 −1.07%, g11 −0.81%, t24 +0.50% (t 0.8). Fresh seeds 16–25:
    pooled −0.61% (t −3.1), g17 −3.27% (t −6.2), g19 −2.05%, worst test g23 +0.54% (t 0.9).
  - `SLACK_F` 3: −0.09%; 10: +1.28% (harmful). `SLACK_D`, `SLACK_R` variants hurt t24.
  - Judge of `577d9ae` (`SLACK_F` 1): 91.76 (within the ±1 judge noise).
- **Verdict:** worked (`SLACK_F` = 1 on); the other terms failed.
- **Lessons:** a time price is only right where distance is free; beyond the allowance the real km price
  already steers, and an extra time term double-counts (t24). The judge cannot resolve 0.5% changes; local
  fixed-work statistics can.
