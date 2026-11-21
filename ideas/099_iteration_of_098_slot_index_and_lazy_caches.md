# 099 – Slot-index array and lazy slow-path caches

- **Parent:** 098 (and 087)
- **Date:** 2026-11-21

## Idea

Three exact changes in `bestInsertImpl`:

1. Keep the slot-cache index of each of c's days at the current position (`cur[k]`) instead of a per-day
   counter `cnt[q]` that is reset to zero for all Q days on every call and read through `cd[k]`.
2. `slotTau` is reset only when the slow path (later tau) is first needed in a call. It is reset in every
   call so far, and the slow path is rare (1.4M of 39.5M positions on r22).
3. Cache `slotEq` per slot (lazily reset like `slotTau`).

## Why

- After 098, a profile without inlining puts 55% of the r22 time in the body of `bestInsertImpl` itself, with
  `fastSlot` at 37%.
- Its per-position work is index arithmetic and cache lookups.

## Expected effect

Decision-identical, a few % faster.

## Implementation notes

`kOf[q]` maps a day to its index in `cd`. `slotEqC` uses NEG as "not computed".

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `4fde2bb` (kept). Judge probe `30adb93` (`results/judge/30adb93.txt`), reverted.
- **Results:**
  - Decision-identical on 5 tests; CHECK_REBUILD / CHECK_FAST / CHECK_PRUNE clean.
  - Local, 10000 iterations: r22, r19 −3%, t24, t18 −2 to −3% time.
  - Judge probe, 8000 iterations: total time of tests 6–25 24.14 → 23.06 s (−4.5% vs 098, 19 of 20 tests faster).
    Against `956bca9` (before 098) it is 25.07 → 23.06 s (−8.0%).
- **Verdict:** worked.
- **Lessons:** the judge rewards removing per-call O(Q) and O(slots) resets more than local timing shows.
