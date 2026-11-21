# 082 – O3 / unroll pragma on the judge

- **Parent:** 066 (and 012, 026)
- **Date:** 2026-11-21

## Idea

`#pragma GCC optimize("O3,unroll-loops")` at the top of the file (the judge compiles with `-O2`), measured with
a fixed-iteration judge probe.

## Why

012 measured the pragma only locally (same time). The judge's CPU reacts differently to code changes: 067 gained
only there. A probe costs one submission, because the 080 reference probe (`e70d810`) has the same decisions.

## Expected effect

Decision-identical; judge time −3% or better.

## Implementation notes

Pragma before the includes; no target pragmas (an illegal instruction would crash on the judge).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `19f0074` (probe), reverted right after.
- **Results:**
  - Locally the output is identical (4 tests) and the time is the same (±2%).
  - Judge probe: every test the same cost as both reference probes; total time 25.60 s (the faster of the two
    reference probes per test) → 26.87 s, **+5.0%**. 22 of 25 tests are slower: t23 +16%, t21 +12%, t20
    +11%, t22 +9%.
- **Verdict:** failed.
- **Lessons:** O3 and unrolling make the judge slower (bigger code in the hot loops); `-O2` stays.
