# 106 – Run-skipping delay propagation

- **Parent:** 098 (and 079)
- **Date:** 2026-11-21

## Idea

In the per-stop record (`PS`), store the index of the next "special" stop (one with lateness slack or a wait)
and the priority sum of the plain stops before it. Between special stops every stop is already late and adds no
wait, so a delay adds `(x − cw) · runW` for the whole run in one step. `w` and `nxt` fit in 16 bits (w ≤ 1000,
day length ≤ N ≤ 1500), so the record stays 16 bytes.

## Why

Propagation is 16–32% of the work at judge level (t06, t24); 079 showed that the delay mostly runs through
late stops.

## Expected effect

Decision-identical; propagation steps −50% on t24/r22, time −5 to −10%.

## Implementation notes

`propagate()` helper used by `lateIncrease`, `fastSlot` and `laterSlotCost`; the suffix pass in `simulateDay`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch kept outside the repository; not committed).
- **Results:**
  - Output identical to the release candidate on six tests (FIXED_ITERS 3000); the checks pass.
  - Propagation steps only −2.4% (t24 329M → 321M) and −3.3% (r22 752M → 727M).
  - Time (FIXED_ITERS 10000): r22 2.87 → 3.94–4.21 s, t24 1.78 → 2.22, r17 1.39 → 1.65.
- **Verdict:** failed (+25–45% time).
- **Lessons:** almost every late stop is special (each has its own slack or a wait), so runs are short. The
  extra pass in `simulateDay` and the larger per-step work cost far more than the skipped steps.
