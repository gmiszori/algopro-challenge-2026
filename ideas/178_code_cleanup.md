# 178 – Code cleanup

- **Parent:** 016, 177
- **Date:** 2026-11-24

## Idea

Make `src/utvonal.cpp` easier to read and remove what is not used any more, without changing a single decision of
the solver (as 016 did, the base is `59c6ccb`).

Removed (dead with the released parameters):

- The random ruin branch (`R_RND` = `R_STR` since 072), the other acceptance rules (`ACC` 0 and 2, 139), the
  switches `SQUEEZE`, `OLD_FIRST`, `HOMEADD` (always on), the "0 = off" branches of `RUIN_CW`, `FM_AT`, `FM_TRIAL`,
  `FM_CHOICE`, `STALL_F`, `NBR_C`, the macro `WORK_W_DEFAULT` (the environment variable `WORK_W` stays).
- The unused parameter of `dayCost`, the unused variable of `lateIncrease`, the slot counting of `insertCustomer`
  (the slots always come from the insertion search, 087), the `minIn.empty()` check (filled first in `solve`).

Reordered and extracted:

- All parameters are in one block at the top (still `#define` with `#ifndef`, so `-DNAME=value` works).
- `beginMove` and `undoMove` (were written twice: main loop and `repairPool`), `removeRoute` (twice in `fleetMin`),
  `rememberOldPlaces` (167), `switchBound` (130), `readInitSolution` (`INIT`).
- Comments that stood before another function (`removeMarked`, `reinsert`, `insSlot`, `ownLate`, `fleetMin`) are at
  their place; the duplicated comment of `repairPool` is gone; the instance globals are explained; the two-phase
  loop of `bestInsertImpl` is indented.

Kept on purpose: the unused random draw of the whole-route ruin and the never-cleared candidate marks (both change
the random stream or the decisions), the `CHECK_*` builds, `FIXED_ITERS`, `SEED`, `INIT`, `ROUTE_CAP`, `WORK_*`.

## Why

Requested by the user; the final round is offline, so the code must be readable by hand.

## Expected effect

Identical output of every deterministic run, the same speed.

## Implementation notes

Verification: fixed-work runs (virtual clock, so also fleet minimisation, stall reset and squeeze) must have the same
stdout and the same stderr, including the work counters; the same for `FIXED_ITERS`; `CHECK_FAST`, `CHECK_REBUILD`,
`CHECK_SPLIT` and `_GLIBCXX_ASSERTIONS` builds; a timing comparison of the two builds; fuzz of the judge build.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
