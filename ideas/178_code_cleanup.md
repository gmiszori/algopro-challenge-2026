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

- **Commit:** `7b30c97`; logged run at `e33ea9e` (idea `178`, the same source).
- **Identity against `59c6ccb`:** fixed-work mode, stdout and stderr (with the work counters) equal in 261 of 261 runs (185 instances;
  fleet minimisation in 255, stall reset in 65, squeeze in 5 of them); `FIXED_ITERS` 12000: 21 of 21 outputs equal;
  `CHECK_FAST` + `CHECK_REBUILD` + `CHECK_SPLIT` and `_GLIBCXX_ASSERTIONS` builds: 42 of 42 runs clean and feasible. `CHECK_PRUNE` was
  only compiled.
- **Time** (user time, 4 seeds, new / old): t24 1.004, u22a 1.004, t18 1.006, t12 0.999, r21 1.005, r16 0.892. Equal up to noise; the r16
  value is unexplained and was not measured again.
- **Local run:** all feasible, sum 4.796 (`59c6ccb`: 4.792, one run each).

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00_pelda | 110.00 | 0.909091 | 0.751315 | 9.92 |
| t04_bekescsaba | 2536421.96 | 0.989583 | 0.969073 | 9.92 |
| t06_budapest | 34343924.75 | 0.978339 | 0.936414 | 10.12 |
| t12_budapest | 25358216.15 | 0.962213 | 0.890868 | 10.12 |
| t18_budapest | 70179858.27 | 1.001712 | 1.000000 | 10.12 |
| t24_kecskemet | 207809723.40 | 1.010540 | 1.000000 | 10.12 |

- **Not done:** `tools/fuzz.sh` was not run on this code and it was not submitted; run the fuzz before submitting it.
- **Phase shares** (main loop, one seed each on t24 / u22a / t12): insertion scan 66 / 73 / 75%, `insertCustomer` 18 / 13 / 9%,
  `removeMarked` 7 / 6 / 5%, `candRoutes` 3 / 2 / 4%, undo 3%, accept (`compact`, `reindex`, new best) 1%, `switchBound` 0.6–0.8%, the rest
  below 1%.
- **Verdict:** worked (same decisions, 21 lines shorter, all parameters in one place).
- **Lessons:** the fixed-work mode compares the whole search byte by byte, also the time-driven parts that `FIXED_ITERS` skips.
