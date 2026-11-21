# 071 – Forward-slack shortcut for the delay propagation

- **Parent:** 067 (and 004)
- **Date:** 2026-11-21

## Idea

Per stop, the forward slack fsl[j] = the largest arrival delay at stop j that changes no lateness at j or later
(waiting absorbs delays; a late stop with W > 0 allows none), computed in `simulateDay`. If an insertion's
delay at the next stop is within it, the lateness change is 0 and the return time comes from the suffix time
map in O(1): `fastSlot`, `laterSlotCost` and `lateIncrease` skip their propagation loops. Decision-identical.

## Why

Work breakdown on t24 (weights of 057): propagation 27%, simulation 24%, copies 25%, positions 11%; 2.2·10⁹
propagation steps per run, each reading another matrix row.

## Expected effect

Fewer propagation steps; faster on the judge if those scattered reads matter.

## Implementation notes

`fsl` (stop-indexed) in `GRoute`. Byte-identical on 8 tests; CHECK_REBUILD/CHECK_FAST/CHECK_PRUNE clean.
Propagation steps on t24 (fixed 8000 iterations) 351M → 257M (−27%); local time −2%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `ff1ca05` (judge probe `94de5ab`), reverted in `27c000d`.
- **Results:** judge times of the identical fixed-work run vs the 067 probe: 24 3.180 → 3.337 s, 21 2.096 →
  2.116, 18 1.001 → 0.982, 23 1.228 → 1.245; within noise.
- **Verdict:** failed (neutral).
- **Lessons:** the skipped propagation steps were cheap; neither the matrix nor the propagation is the judge's
  bottleneck after 067. Further pure-speed work has small expected value.
