# 005 – Incremental slot evaluation (fast path at unchanged τ)

- **Parent:** 004
- **Date:** 2026-11-20

## Idea

Profiling 004 on t24 shows that ~85% of the time is spent simulating whole day sequences per slot (dayCost
35%, dayPass1 24%, building the temporary sequence 25%). Replace that with an incremental evaluation that is
O(1) in most cases, and keep the 004 code as the exact slow path:

- In `rebuild`, store per route and day (at the route's current τ): service start `st[j]` and departure
  `dep[j]` of every stop, load after every stop, prefix max load, suffix max load, day distance, day
  lateness and the urban flag.
- **Fast path:** evaluate inserting c at slot k of day q *at the current τ*:
  - capacity: `max(prefix loads up to k−1) + e_c ≤ C`, `load_{k−1} + f_c ≤ C`, `max(suffix loads from k) + f_c ≤ C`;
  - time: arrival at c from `dep[k−1]` (or τ), then propagate the delay forward stop by stop, updating the
    lateness change, and **stop as soon as the service start of a stop is unchanged** (waiting absorbed the
    delay); the return time then stays the old one;
  - feasible if the new return ≤ τ + M; cost = fee + km over the allowance (distance + d(prev,c) + d(c,next)
    − d(prev,next), tariff switched to urban if c is urban) + lateness.
- If every day of c is feasible at the current τ, then τ stays optimal (τ* never decreases on insertion and
  the current τ already satisfies all days), so the fast-path delta is exact.
- Otherwise (the duration limit would force a later τ), fall back to the 004 code for that position.

## Why

The search is iteration-bound on the big tests (004: t24 ≈ 8k iterations in 7.5 s and noisy results). The
fast path replaces O(day length) copying and two simulations per slot by a few operations plus a usually short
forward propagation.

## Expected effect

- Exactly the same insertion decisions as 004 (same costs for a fixed sequence of decisions).
- Iterations: t24 ×3 or more vs 004, t18/t12 ×2.
- Mean cost over seeds lower on t18 and t24 (t24 G/X ≥ 0.92).

## Implementation notes

- Per-day arrays are stored flat per route (offsets per day) to keep `rebuild` cheap.
- Lateness change: for stops j ≥ k, `w_j · (max(0, s'_j − b_j) − max(0, s_j − b_j))`.
- The slot cache of 004 is kept: the fast result per (day, slot) is cached; the slow path is used per position
  only when some day of c is infeasible at the current τ.
- Verification: a debug check (non-EVAL, behind a macro) compares the fast delta with the slow delta on random
  insertions.
