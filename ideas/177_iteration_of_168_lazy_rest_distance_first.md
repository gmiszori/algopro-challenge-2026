# 177 – Lazy rest of the route, distance first in fastSlot

- **Parent:** 168 (what is left in the scan), 165 (insertion scan rewrite)
- **Date:** 2026-11-24

## Idea

Two exact (decision-identical) changes in the insertion scan:
- **Lazy rest:** `tauRest` and `restCur` (a loop over the days on which c is inactive) are computed at the first position that
  survives every pruning, not at the start of every call; the loop runs over the set bits instead of testing every day.
- **Distance first:** `fastSlot` computes the distance cost and compares it with the limit before it loads the capacity,
  duration and schedule arrays.

## Why

Measured (6000 iterations, seed 1): only 25% (t24), 23% (u22a), 28% (r16), 37% (t18), 47% (g23) of the calls reach a position
where the rest is needed. The distance and lateness bounds alone prune 58–88% of the positions (145), but `fastSlot` first loads
three capacity arrays and the schedule. The judge is memory-bound on big tests (066), so skipped loads may count more there.

## Expected effect

Local time −2 to −6%; the judge decides (probe).

## Implementation notes

Patched copy build/x178/fs.cpp, macros `LAZY_REST`, `DIST_FIRST` (default 1). A slot that the distance rules out returns
`FAST_LB` before the capacity checks, so an infeasible slot may be cached as a lower bound: the position is skipped
either way. Checked by identical outputs (md5) at `FIXED_ITERS` 12000.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
