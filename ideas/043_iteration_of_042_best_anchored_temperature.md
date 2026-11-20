# 043 – Temperature anchored to the best cost, not the start cost

- **Parent:** 042 (code of `d41bba9`)
- **Date:** 2026-11-21

## Idea

Today the SA temperature is `temp0 · (TEMP_END)^frac` with `temp0 = TEMP_FACTOR · startCost / N`, fixed at the
start of the R&R. The start cost is a poor and instance-dependent reference: the construction is 1.65–2.5×
the final cost (t24 547M → 214M, g22 135M → 74M, t18 116M → 70M), so the effective temperature relative to
the real cost scale differs by ~1.5× between instances and is far too hot for the first part of every run.

New (`TEMP_ANCHOR=1`): `temp = TEMP_FACTOR_B · bestCost / N · (TEMP_END)^frac`, with bestCost the best cost so
far (updated whenever it improves). The temperature follows the cost scale the search has actually reached;
the schedule's shape (geometric in time, same end ratio) is unchanged.

## Why

- 039/041/033: the hot start phase erases any start structure; t24's best drops from 547M to 234M in the first
  1.5 s, i.e. most of the first seconds run at a temperature set for a cost 2.5× too high.
- 006 tuned `TEMP_FACTOR = 6` against the start cost; the best-anchored factor equivalent at the end of a t24
  run is ~6 · 547 / 214 ≈ 15, for g22 ~11, for t18 ~10: the effective temperature is instance-dependent today.
  Anchoring makes the same factor mean the same thing everywhere (robustness for the hidden tests).

## Expected effect

Big tests (compute-bound): −0.5 to −1.5% cost if less time is wasted hot; t12/t06/t18 neutral. The right
factor is unknown: screen `TEMP_FACTOR_B` ∈ {6, 10, 15}.

## Implementation notes

- Macros `TEMP_ANCHOR` (default 0 = today, decision-identical) and `TEMP_FACTOR_B` (default 10). In
  `ruinAndRecreate`: where the temperature is recomputed (every 16 iterations), if `TEMP_ANCHOR`:
  `temp = TEMP_FACTOR_B * bestCost / N * pow(TEMP_END, frac)` (`frac` as today, time or iteration based).
- Smoke test: t24, g22 seed 1. Screening: 10 seeds, full speed, t24, g22, g20, g23, t18, g19, plus t12, t06
  as the no-harm check; each factor vs `TEMP_ANCHOR=0`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
