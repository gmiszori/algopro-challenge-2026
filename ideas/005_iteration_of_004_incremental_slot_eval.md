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

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `f1f9e67` (results/log.csv, idea 005, 2026-11-20).
- **Results:** logged run:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 9.16 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 35,639,254.01 | 0.9428 | 0.837977 | 8.52 |
| t12 | 26,004,973.06 | 0.9383 | 0.826038 | 8.52 |
| t18 | 78,820,993.01 | 0.8919 | 0.709480 | 8.52 |
| t24 | 227,460,287.39 | 0.9232 | 0.786939 | 8.52 |

  Sum of the 5 local scores: 4.1295 (single run; t06 and t18 had unlucky runs, see the seed means).

  Seeds 1–3, mean cost and iterations, 004 → 005: t12 26.20M → 26.13M (54k → 103k), t18 78.09M → 78.02M
  (55k → 83k), t24 237.40M → 229.41M (8.5k → 23.5k, −3.4%). t06 seeds 1–4: 34.86M → 34.81M (41k → 98k).

  Implementation went beyond the notes above in three exact ways, found by profiling:
  1. **O(1) infeasibility test:** the duration at any τ is `max(D_q, E_q − τ)`, so an insertion is infeasible
     for every τ iff capacity fails or the no-wait duration `D_q + t(prev,c) + V + t(c,next) − t(prev,next)`
     exceeds M. Before that, 15.6M of 19.7M slow-path positions on t24 were infeasible ones.
  2. **Lower-bound pruning:** when the fast path fails only on duration, its cost at the current τ is still a
     lower bound for any later τ, so positions are pruned before the slow path.
  3. **Incremental re-costing of the other days at a later τ:** only lateness changes; the departure delay is
     propagated until waiting absorbs it (`lateIncrease`).
  All fast results (costs, infeasibility claims, re-costing) were verified against the exact code with the
  `CHECK_FAST` build on all 6 tests (no mismatch).

- **Verdict:** worked for speed (t24 ×2.8, t12 ×1.9, t18 ×1.5; prediction t24 ×3 almost met), t24 cost −3.4%.
  The 3-seed mean G/X on t24 is 0.915 (prediction ≥ 0.92 ✗, the logged run reached 0.923). t06/t12/t18
  unchanged.
- **Lessons:**
  - The first fast path alone gave no speedup on t24: the duration limit binds for most candidate slots, so
    the exact fallback ran nearly always. Measuring *why* the fast path fails (counters) was the key step.
  - t12/t18/t06 do not improve with more iterations → the next ideas must change the search itself (removal
    relatedness, acceptance, route-level moves), not its speed.
  - The first run of a freshly built binary on macOS again took longer (example: 9.16 s).
