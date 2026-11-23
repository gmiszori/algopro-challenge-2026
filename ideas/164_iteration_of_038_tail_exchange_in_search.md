# 164 – Tail exchange inside the search

- **Parent:** 038 (polish diagnostic)
- **Date:** 2026-11-23

## Idea

2-opt* as a search move: cut route A after a seed customer c and route B before a neighbour j of c, exchange the
tails. Once per iteration, the best of up to 3 partner routes is accepted below the current cost + `TAIL_C` · T.

## Why

038 tested 2-opt* only as a final polish. A ruin of at most 55 customers cannot exchange long tails, so the move
could matter in the middle of the search, when the grouping is decided.

## Expected effect

Pooled −0.2% or better on the fixed-work screen.

## Implementation notes

Both new routes are built with `rebuild` (≈ 10 µs a pair), swapped in on acceptance.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (tested on a copy of `37b2ac3`; not merged).
- **Results:** 40–80% of the tries are infeasible; 80–370 improving exchanges per run. Fixed-work judge-level
  screen, 11 instances × 6 seeds, pooled: `TAIL_C` 0 +0.16% (t 1.5), 0.3 +0.15% (t 1.2), 1.0 +0.20% (t 1.5).
- **Verdict:** failed.
- **Lessons:** the R&R neighbourhood covers tail exchanges during the search too, not only at the end.
