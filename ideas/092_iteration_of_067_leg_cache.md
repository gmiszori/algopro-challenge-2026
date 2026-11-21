# 092 – Per-stop leg cache for the delay propagation

- **Parent:** 067 (and 066)
- **Date:** 2026-11-21

## Idea

Every propagation step in `fastSlot`, `laterSlotCost` and `lateIncrease` reads `TT(stop, next stop)` from the
15 MB matrix: a random access. Store each stop's leg to the next stop (distance and time) in a route array with the
layout of `st`, filled in `simulateDay`. Propagation then reads only contiguous route data, and `D(prev, next)`
in `fastSlot` comes from the same array.

## Why

The judge is memory-bound (066: 0.44× local speed on t24), and matrix locality paid +30% there (067).

## Expected effect

Decision-identical, 5–15% faster on the judge's big tests.

## Implementation notes

`GRoute::leg` (`vector<DT>`); the CHECK_REBUILD comparison includes it.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `42f82ad`; probe `c57c68a` (`results/judge/c57c68a.txt`); both reverted (`c8f0ad5`, `2cc562d`).
- **Results:**
  - Decision-identical; CHECK_REBUILD / CHECK_FAST clean.
  - Local, 12000 iterations: r21 −10%, r22 −7%, g22 +3%, t24 +3%; 8 parallel runs +9%.
  - Judge probe, 8000 iterations: total time of tests 6–25 ratio 0.998 vs `e70d810`, 1.008 vs `cb71c49`. Per
    test −9% to +9% (noise between the two reference probes is up to ±16%).
- **Verdict:** failed.
- **Lessons:** the propagation's matrix reads are not the judge's bottleneck (consecutive stops are close after
  067's renumbering).
