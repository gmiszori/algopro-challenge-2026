# 110 – Lateness-heavy construction

- **Parent:** 108
- **Date:** 2026-11-21

## Idea

Every second construction sees the priorities `CONS_LATE` times heavier, then its routes are rebuilt with the
real priorities and compete on cost as usual.

## Why

The v192 construction is 108.9M against ~33M final, with 44M of lateness. The greedy insertion accepts any
lateness below a 34-day route fee. A start closer to the final structure might decide the basin better.

## Expected effect

A cheaper start, fewer bad basins.

## Implementation notes

W scaled around `construct`, routes rebuilt afterwards. `CONS_LATE` 1 = off.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** v192 start 108.9M → 90.0M (×10, 14 routes); fixed-work on five grouped instances, seeds 1–8:
  ×10 +0.53% (t 1.6), ×100 +0.76% (t 2.3).
- **Verdict:** failed.
- **Lessons:** the start does not decide the basin (see also 111): the hot phase rebuilds it either way.
