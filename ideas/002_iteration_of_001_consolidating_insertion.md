# 002 – Consolidating cheapest insertion with exact τ, for every test

- **Parent:** 001
- **Date:** 2026-11-20

## Idea

Replace both baselines of 001 (singletons for K = N, "open a route only if nothing fits" greedy for K-limited)
with one construction that is used on every test:

1. **Exact optimal τ.** For a fixed sequence the return time on day q is `max(τ + D_q, E_q)`: every leg is a
   function `x ↦ max(x + t, a) + V`, and compositions of these keep that form. Lateness is non-decreasing in τ
   and the route is feasible iff `D_q ≤ M` and `τ ≥ E_q − M` for every running day q. So the best τ is
   `τ* = max(T, max_q(E_q − M))`, and a route's cost becomes a function of its sequence alone.
2. **Cheapest insertion with real costs.** Insert the customers one by one, in a given order. For each
   customer, evaluate every position of every route by the exact change in total cost: fixed fee on days the
   route starts running, urban/rural tariff switch, km over the allowance and lateness, all per day at the new
   τ*. Also evaluate **opening a new singleton route** (if fewer than K routes exist). Take the cheapest option.
3. **Multi-start.** Repeat the construction with different customer orders (farthest from the depot first,
   by time window, by deadline, then random noisy farthest-first orders) until ~8.5 s, and keep the best. On
   K-limited tests, if no order produces a feasible solution, fall back to the 001 rule (open only when
   nothing fits). Singletons stay as a last-resort fallback when they are feasible.

## Why

The fixed fee S (≈ 44–100k per running car per day) dominates the cost. On K = N tests 001 runs one car per
visit (t24: 504 cars/day; G implies ~54). Inserting into an existing route costs only the extra km and
lateness on the customer's active days, plus S on days the route did not run before; that is usually far
cheaper than S on every active day. On K-limited tests 001 never compared "open a route" with "squeeze in",
so it produced lateness worth 50–60% of the cost; the real-cost comparison fixes that. Exact τ removes the
crude candidate set of 001.

## Expected effect

- All tests feasible, runtime ≤ 9 s.
- t24 cars/day 504 → under 100, G/X > 0.5. t06 G/X > 0.5.
- t12 and t18: lateness share far below 50%, G/X > 0.4.
- Local sum of scores well above 0.43 (target > 1.0).

## Implementation notes

- Per route keep: the sequence, the per-day active subsequences, per day `E_q` and the cost at the current τ.
- Inserting c only changes the subsequences of c's active days. New τ* = max(τ of the other days, E_q − M of
  c's new days). τ* never decreases on insertion (triangle inequality). If τ* grows, the other days must be
  re-costed at the new τ; memoise that per (route, τ) during the position scan.
- Day evaluation: pass 1 (capacity, `D_q ≤ M`, `E_q`), pass 2 (cost at τ). O(active customers of that day).
- Complexity per construction ≈ N × (total positions) × (active days of c) × (day length): for t24 about
  1263 × 1263 × 15 × 10 ≈ 2.4·10⁸ → well under a second, so several starts fit.
- Risk on K-limited tests: opening routes when cheaper may use up all K routes early; then later customers do
  not fit. Mitigated by the fallback.
