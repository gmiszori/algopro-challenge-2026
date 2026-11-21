# 087 – Reuse the insertion search's day slots in insertCustomer

- **Parent:** 059 (and 031)
- **Date:** 2026-11-21

## Idea

`insertCustomer` computed c's slot on each of its days by walking every customer before the position (O(dseq/2)).
`bestInsertImpl` already has these counts (`cnt`) at its best position: store them at every new best
(`insSlot`), carry them through `reinsert`'s route scan, and pass them to `insertCustomer`.

## Why

The work model put "copy" at 23% of the work on g22; the slot walk is part of it.

## Expected effect

Decision-identical, a few % less time.

## Implementation notes

`insertCustomer(r, c, pos, knownSlot = nullptr)`; the other callers keep the walk.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `f4c1ca3` (kept).
- **Results:**
  - Decision-identical (t06, g22, g19, t24), CHECK_REBUILD clean.
  - 12000 iterations: g22 −1.0%, t24 −2.0%, g20 −2.0% time.
  - A sample profile of g22: `bestInsertImpl` body 42%, `fastSlot` 35%, `simulateDay` 8%, copies ~0%.
- **Verdict:** worked (small).
- **Lessons:** the work model's copy weight overstates real time; the insertion search is ~80% of the run.
