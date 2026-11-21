# 101 – Forced move: no no-op recreate

- **Parent:** 100 (search-side follow-up to the speed work)
- **Date:** 2026-11-21

## Idea

After a ruin, with probability `FORCE_P` one removed customer (the victim) may not be put back between the same
neighbours as before on any of its days. The other removed customers are reinserted as usual.

## Why

A diagnostic counted the iterations whose recreate restores the exact solution that was ruined (no-op):

- 19–46% of all iterations, depending on the test;
- 9–17% of the time in the last third of the search;
- about 90% of ruins of 1–5 customers.

These iterations cost time and cannot move the search.

## Expected effect

Fewer no-op iterations (t18 below 10%), and a small gain where the end of the search is short of moves
(r22, t24).

## Implementation notes

- Globals `forbidC` and `forbidR`, plus the old per-day neighbours `forbidPrev[64]` and `forbidNext[64]`.
- `forbiddenSlots(r, c, slot)` checks per-day prev/next equality with the old neighbours. It is applied at both
  `if (delta < best)` points of `bestInsertImpl` when `forbidHere` is set.
- `reinsert`'s scan lambda sets `forbidHere` (a local `cur` shadows the routes inside `bestInsertImpl`).
- The victim is chosen after `ruin()`; `forbidC = -1` is reset after the recreate loop.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (reverted before committing).
- **Results:** fixed-work, realistic suite, seeds 16–25, against rc099 (positive = worse):
  - `FORCE_P` 1.0: no-op share on t18 down to 4–6%. Pooled +0.08%; r19 +0.66, r14 +0.35, t18 −0.18, t24 −0.36%.
  - `FORCE_P` 0.5: pooled +0.12%; r20 +0.64%.
- **Verdict:** failed.
- **Lessons:** the no-op iterations are cheap and act as a free "stay" step of the SA. A forced move at the
  victim mostly costs a worse acceptance mix on the grouped and urban types, more than it gains on t18 and t24.
