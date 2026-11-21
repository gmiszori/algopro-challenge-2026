# 083 – Approximate lateness in the hot phase (with a phase-compute diagnostic)

- **Parent:** 065 (and 035)
- **Date:** 2026-11-21

## Idea

1. Diagnostic: in fixed-work mode, the virtual clock runs F times slower in a time window
   (`PH_A`, `PH_B`, `PH_F`). This gives that phase F× the iterations and shows where extra compute pays off.
2. Until `APPROX_END` of the search, `fastSlot` skips the delay propagation: the lateness change after c is taken
   as 0, and the return time comes exactly from the slot's time map. Acceptance still uses the exact cost.

## Why

- Propagation is the largest share of the work on g22 (15.6 steps per fast slot).
- If extra iterations pay off in the hot phase, a cheap approximate evaluation there would act like extra
  compute.

## Expected effect

- Diagnostic: unknown.
- Approximation: if the hot phase is compute-sensitive, −0.2% or better.

## Implementation notes

`approxLate` is set with the temperature, every 16 iterations. The diagnostic clock is in `elapsed()` (non-EVAL
only). The screens use wrapper scripts as binaries (the cache is keyed by binary hash).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `1eb40d2` (code, default off), reverted in `766e283`.
- **Results:** judge level, seeds 16–25, against the release candidate.
  - Diagnostic, F 2.5 in [0.5, 4.0] / [3.5, 7.0] / [6.5, 10.0] s (×1.52–1.6 iterations):
    - pooled −0.27% (t −2.6) / −0.33% (t −4.4) / −0.26% (t −8.0);
    - the late window improves every test.
  - Approximation, `APPROX_END` 1.0: g22 117M instead of 75M, with *fewer* iterations (6084 vs 11184).
  - `APPROX_END` 0.15 / 0.3 / 0.6: pooled +0.61 / +1.13 / +2.63%; g22 +0.9 / +2.0 / +6.0%, t18 +1.7 / +2.6 /
    +3.4%.
- **Verdict:** failed. The diagnostic is kept as knowledge.
- **Lessons:**
  - Extra compute is worth about the same in every phase: +50% iterations in any third of the run gives about
    −0.3% (≈ +0.5 judge points), and the late phase gives it most reliably.
  - The downstream lateness must stay exact. Positions chosen without it create lateness that forces later
    departures and slow evaluations, and the search falls apart.
  - Stops walked by the propagation on g22: 55M become late, 44M stay on time, 6M were late already. Most need
    their own slack, so there is no closed-form shortcut (see 079).
