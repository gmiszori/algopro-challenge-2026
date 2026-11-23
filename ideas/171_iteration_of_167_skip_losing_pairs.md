# 171 – Skip customer / route pairs that keep losing

- **Parent:** 167 (old route and position first)
- **Date:** 2026-11-23

## Idea

Remember, per customer and candidate route, how often in a row the pair lost the insertion. From `SK_L` losses on, scan
the pair only every `SK_K`-th time. The old route is always scanned.

## Why

Diagnosis (t24, u22a, m21a, g19, g23; seed 1, 20000 iterations): in the second half of the search, pairs with at least
16 losses in a row are 67–82% of the other-route scans, win 0.6–1.5% of them, and cost as much per scan as the rest.
They hold 13–23% of the other-route wins.

## Expected effect

15–20% less time for a small loss per iteration.

## Implementation notes

Patched copy build/x171/sk.cpp (not committed): `pairLoss[c][route < 64]`, reset for the new and the old route when a
customer moves, only in the recreate of the main loop.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted.
- **Time** at `FIXED_ITERS` 20000 (6 instances × 2 seeds, against 167), geometric mean: `SK_L`/`SK_K` 16/2 0.910,
  16/4 0.862, 8/4 0.815, 4/4 0.791.
- **Screen** (judge-level fixed work, 13 instances × seeds 31–34; the saved work is credited): 16/2 +0.063% (se 0.144),
  16/4 +0.356% (t 2.9), 8/4 +0.325% (t 2.5), 4/4 +0.720% (t 5.4).
- **Verdict:** failed (worse the more is skipped).
- **Lessons:** the rare moves to a route that keeps losing are worth more than their frequency suggests; inexact skips
  lose again (020, 061, 103).
