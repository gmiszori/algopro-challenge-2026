# 070 – Bidirectional matrix rows and per-route leg arrays

- **Parent:** 067
- **Date:** 2026-11-21

## Idea

Store the matrix as m4[c][x] = {d(c,x), t(c,x), d(x,c), t(x,c)} so every lookup of an insertion of c comes
from row c, and keep each route's own legs (prev → next) in slot-indexed arrays filled by `simulateDay`.
Decision-identical.

## Why

067 showed the judge is memory-bound; the insertion reads `TT(prev, c)` from a different row for every
position, and `TT(prev, next)` / the propagation legs from more rows.

## Expected effect

Fewer cache misses per insertion on the judge's big tests.

## Implementation notes

`buildM4()` after `renumber()`; `legT`/`legD` in `GRoute`; `fastSlot`, `slotEq`, `laterSlotCost`,
`lateIncrease` use them. Byte-identical on 6 tests; CHECK_REBUILD/CHECK_FAST clean. Local time unchanged.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `a813566` (judge probe `7ee0e5c`/`94dbf2b`), reverted in `2330d9e`.
- **Results:** judge times of the identical fixed-work run vs the 067 probe: 24 3.180 → 3.181 s, 21 2.096 →
  2.196, 22 2.163 → 1.873, 23 1.228 → 1.323; all within the ±7% noise of 069.
- **Verdict:** failed (neutral).
- **Lessons:** after 067 the matrix lookups of the insertion are no longer the judge's bottleneck.
