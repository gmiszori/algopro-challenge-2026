# 080 – 32-bit route data

- **Parent:** 067 (and 045)
- **Date:** 2026-11-21

## Idea

The per-stop and per-slot arrays of a route (`st`, `loadAfter`, `preMax`, `sufMax`, `preA`, `preB`, `sufA`,
`sufB`) become `int` instead of `long long`. `dep` is dropped (it is `st + V`). The NEG sentinel is stored as
NEG32 = −2^30. This halves the per-stop footprint: 72 → 32 bytes.

## Why

In 079, three extra int arrays per stop cost ~20% time locally, so the per-stop data looked memory-bound.
`fastSlot` reads several of these arrays per slot, and 047 found it memory-bound.

## Expected effect

Decision-identical; judge time −5% or better on the big tests.

## Implementation notes

Times and loads fit 32 bits (seconds within a day, loads ≤ a few 10^5). NEG appears only in the identity
entries (`preB` at slot 0, `sufB` and `sufMax` at slot L). There it only ever loses a `max` against real
values, so NEG32 gives the same results.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `ccff760` (code), reverted in `97c45bf`.
  - Judge probes (FIXED_ITERS 8000): reference `e70d810` (release candidate), 080 `cb71c49`.
  - `dd0bc08` is mislabelled: it holds only log rows of a second reference run (a failed revert stopped the
    command chain).
- **Results:**
  - Output identical on 8 tests; `CHECK_*` builds pass.
  - Local time ±1%.
  - Judge probe: every test the same cost; total time 26.15 → 25.88 s (−1.0%). Per test −8.7% to +10.7%
    (noise: t22 +10.7%, t21 −8.6%, t23 −8.7%).
- **Verdict:** failed (neutral). Reverted because the 32-bit range is a risk on unseen inputs for no gain.
- **Lessons:**
  - The judge is not limited by the route arrays' footprint.
  - The 079 slowdown came from the extra work in `simulateDay` (the stack loop), not from memory.
