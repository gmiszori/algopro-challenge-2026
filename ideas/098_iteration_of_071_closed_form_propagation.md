# 098 – Closed-form delay propagation

- **Parent:** 071 (and 079, 092)
- **Date:** 2026-11-21

## Idea

A service-start delay at a stop shrinks by each waiting time it meets. Let `cw_i` be the waiting summed over the
day up to and including stop i, and `s_i = max(0, B_i − st_i)` its lateness slack. A delay that is
`x − cw_{j−1}` at stop j then:

- delays stop i ≥ j by `max(0, x − cw_i)`;
- costs `W_i · max(0, x − key_i)` there, with `key_i = cw_i + s_i`.

`simulateDay` stores `(cw, key, w)` per stop in a contiguous array with the layout of `st`. The propagation loops
of `fastSlot`, `laterSlotCost` (after the slot) and `lateIncrease` evaluate this sum. The steps are independent:
no matrix read, no reads by customer id, no serial `arr` chain. The loop stops at the first stop with
`x ≤ cw_i`, as before, and the return time shifts by `x − cw_{L−1}`.

## Why

- The delay propagation is the main part of the insertion search.
- On r22 it takes 1.7G steps, about 12 per slot evaluation.
- 092 removed only the matrix reads (judge-neutral). The serial dependency of each step on the previous one
  remained.

## Expected effect

Decision-identical; faster on the judge's big tests.

## Implementation notes

- The closed form needs a non-negative arrival shift at the old stop k.
- Without the triangle inequality for travel times, inserting a customer could shift the arrival earlier; the
  old loop stays as the fallback for that case.
- Values fit in `int` (times ≤ ~1.3e5).
- `checkRebuild` compares `cw` and `key`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `8376815` (kept). Judge probe `a494f9b` (`results/judge/a494f9b.txt`), reverted.
- **Results:**
  - Decision-identical on 7 tests; CHECK_REBUILD / CHECK_FAST / CHECK_PRUNE clean.
  - Local, 10000 iterations: r22 −12%, g22 −13%, t24 −8%, r19 −6%, r21 −4%, t18 −3% time.
  - Judge probe, 8000 iterations, vs `956bca9` (the same search without 098): total time of tests 6–25 25.07 →
    24.14 s (−3.7%). 18 of 20 tests faster (21 −8%, 20 −9%, 23 −7%, 24 −6%).
- **Verdict:** worked (small).
- **Lessons:** on the judge, the dependency chain costs more than the memory reads (092 was neutral, this is
  −3.7%).
