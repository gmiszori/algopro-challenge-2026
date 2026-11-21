# 059 – Sequence-only route backups (exact speedup)

- **Parent:** 046
- **Date:** 2026-11-21

## Idea

`touch()` backs up only the sequence of a touched route (into a reused vector) instead of copying the whole
`GRoute` (~22 vectors, ~76 bytes per stop slot plus allocations). A rejected move restores the sequence and
calls `rebuild()`, which recomputes exactly the same day sequences, τ, per-day values and costs.

## Why

73% of the iterations are accepted, so most full copies are thrown away. The copy cost is paid on every touch,
the rebuild only on rejection.

## Expected effect

Exact (same decisions); a few percent less time per iteration. The profile of t24 (macOS `sample`, 6 s) puts
`bestInsertImpl` at 73% of the samples, `simulateDay` 9%, memmove + malloc/free + vector copies ~6%: the copy
share bounds the gain.

## Implementation notes

`BACKUP_LITE` (1 = on). `touchedSeq[x]` holds the sequences; `restoreTouched()` does the undo for both modes
(the SA loop and `repairPool`). The layout of a rebuilt route differs (fresh day slack), which changes only when
a later insertion needs a rebuild, never a value.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
  - Exact: `FIXED_ITERS=3000` outputs identical (`cmp`) on t06, t12, t18, t24 (seed 1) and g22 (seed 2).
  - Time (`FIXED_ITERS=15000`, user s, two alternating runs each, idle machine): t24 3.28 / 3.27 → 3.22 / 3.16
    (−2.7%), g22 5.42 / 5.45 → 5.31 / 5.39 (−1.5%), t18 0.97 / 0.98 → 0.92 / 0.94 (−5%).
- **Verdict:** worked (small exact speedup, on by default).
- **Lessons:** copying is no longer a real cost; the insertion evaluation (73%) is where the time goes.
