# 159 – Urban many-window structure diagnosis (tests 20 / 22)

- **Parent:** 144
- **Date:** 2026-11-23

## Idea

Find the lever behind the ≈ 5% gap to G on the urban many-window type (tests 20 / 22) by analysing our
solutions of the proxies u22a / u20a instead of screening knobs: long runs, route caps, where the cost sits,
and whether the solution is locally optimal for moves the R&R does not make directly. Only light offline
analysis (Python on the output files) and a few long runs; no solver change unless a lever shows up.

## Why

Tests 20 / 22 were the largest point losses of our draws (0.54 / 0.55 points, G/X 0.952). Idea 144 had shown that
compute does not close the gap; the question was what a better solution looks like.

## Expected effect

A concrete structural difference (a move or a grouping) worth ≥ 1% on the type, or a documented "no lever".

## Implementation notes

Scripts in `build/x158` / `build/x159` (not committed): `whatif.py` (strip the urban customers of a mixed route
and reinsert them, exact route costs, checked against the checker's total), `peak.py` (per-route daily stop
counts, τ-binding days), `swap.py` (all exchanges of a customer with its 8 nearest customers of other routes, in
place, exact route costs), `group.py` (neighbour shares, angular concentration), `geo.py` / `wait.py`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (analysis only; solver `a1768b8`).
- **Results** (u22a, N 1350, K = N; base = seed 4 at judge-level work, 108.85M, 22 routes):
  - **Compute:** 1× mean 110.0M (6 seeds), 10× 108.2M, 100× 107.6 / 107.7M; u20a 82.6 / 82.3 / 82.4M. Flat.
  - **Route caps at 10×:** cap 20 → 108.85M, 19 → 108.86M, 18 / 17 → 110.3–110.4M (18 routes); uncapped
    108.22M (21 routes). The route count is not the lever.
  - **Where the cost is:** pure urban car-days (572) 136 km each, a window-free nearest-neighbour tour of the
    same stops is 134 km: the time windows cost little distance; ≈ 71k each, 40.6M. The 188 mixed and 83 rural
    car-days (147 rural customers, 11% of the visits) cost ≈ 65.5M, 60% of the total.
  - **Waiting:** 45% of the duration, but 21% is at the first stop of routes with τ = T (free); the "duration
    bound" reading of 144 is an artefact. τ-binding days: one per route.
  - **Strip the urban customers of a mixed route** (to get the rural tariff): +7.2M to +9.9M net per route; the
    urban routes are full in time (≈ 40k per moved visit, some have no feasible place).
  - **Peak days:** stops per car-day sd 1.4–3.5 around 7–24; not binding (τ at T for 7 of 21 routes).
  - **Swaps:** 7,503 nearby exchanges, 5 improving, 0.01% in total: the R&R optimum is swap-optimal too.
  - **Grouping:** routes are angular sectors (concentration 0.86–0.98) in radial bands; 50% of the 5 / 10
    nearest urban neighbours share the route, 61% among neighbours with window starts within 1 h.
  - **Lateness price:** 1 h late at the median priority = 84 km at P1 (t24: 112 km): windows are effectively hard.
- **Verdict:** failed (no lever found).
- **Lessons:**
  - The urban many-window solutions are locally optimal for every simple move (relocate, swap, 2-opt*, route
    strip) and the grouping is sensible; the gap is a different basin, which more compute, caps, starts and
    sub-solves (131) do not reach.
  - The typical-draw comparison of 2026-11-22 matters more than the G gap: the leader is *not* ahead on 20 / 22;
    their lead (+0.28) is on the K-capped / K-limited tests 21, 12, 7 and on 19.
