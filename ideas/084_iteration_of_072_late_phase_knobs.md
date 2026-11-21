# 084 – Late-phase knobs: end temperature, shrinking ruin, temperature per test

- **Parent:** 072 (and 006, 049, 065)
- **Date:** 2026-11-21

## Idea

Three re-screens at judge level of knobs last tuned under very different conditions:

1. `TEMP_END` (ratio end / start temperature, 1e-3), last screened in 006 (5 seeds, 4 tests). It is relative,
   so the end temperature tripled when 065 tripled the start.
2. A ruin maximum that falls linearly from `RUIN_MAX` (40) to `RUIN_MAX_END` over the search: more
   iterations in the cold phase, where 083 found extra iterations pay off most reliably.
3. `TEMP_FACTOR` 10 / 30 per test, to look for a dependence on iterations per customer (g22: 8, t18: 68).

Also: `RUIN_MAX` 30 / 55 / 75 (last tuned in 007).

## Why

Everything else is near its optimum. These knobs had not been re-checked since the solver and the compute
level changed.

## Expected effect

One of them −0.2% or better, pooled.

## Implementation notes

Macros only; `ruinMaxNow` is set with the temperature.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (screen binaries only).
- **Results:** judge level, seeds 16–25, against the release candidate; change% > 0 is worse.
  - `RUIN_MAX` 30 / 55 / 75: +0.29 (t 2.1) / +0.01 / +0.28% (t 2.5).
  - `TEMP_END` 3e-4 / 1e-4 / 3e-3: −0.04 / +0.14 / +0.13%. With 3e-4, g19 −1.1% and g23 −0.9%, but g22 +0.4%,
    g14 +0.7%.
  - `RUIN_MAX_END` 20 / 10 / 60: −0.06 / +0.17 / +0.07%. Iterations ×1.27 / ×1.5 / ×0.85, so the extra
    iterations of small ruins are worth little.
  - `TEMP_FACTOR` 10 / 30: +0.13 / +0.15%. No pattern by iterations per customer: t24 worse both ways, g22 likes
    hotter, g19 colder; all |t| < 2.2.
- **Verdict:** failed (every knob at its optimum).
- **Lessons:**
  - The scalar knobs are on a flat optimum at judge level. Per-test optima differ within noise only, and no
    instance quantity predicts them.
