# 090 – Far-first and tight-window-first insertion orders

- **Parent:** 089
- **Date:** 2026-11-21

## Idea

Add two orders to the recreate step: farthest from the depot first (SISR), and tightest window first. The mix is
set by cumulative probabilities `O_RAND` / `O_DAYS` / `O_FAR`; the defaults (0.5 / 1 / 1) keep the old mix.

## Why

Far and tightly constrained customers are the hardest to place; inserting them first leaves the flexible ones to
fill gaps.

## Expected effect

−0.1 to −0.3% on the urban and scattered types.

## Implementation notes

One `urand()` draw as before, so the default is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (screen binaries only).
- **Results:** judge level, realistic suite.
  - Seeds 16–25:
    - far 1/3 −0.17% (r22 −0.8%, t −3.4; r21 −0.56%);
    - tight window 1/3 −0.06%;
    - all four orders −0.03%.
  - Seeds 26–35: far 1/3 −0.02%; far 1/2 +0.18%; far instead of days +0.23%.
- **Verdict:** failed (noise).
- **Lessons:** the recreate order is not a lever.
