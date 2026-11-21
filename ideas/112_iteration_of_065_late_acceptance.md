# 112 – Late acceptance instead of simulated annealing

- **Parent:** 065
- **Date:** 2026-11-21

## Idea

Replace the SA acceptance with Late Acceptance Hill Climbing: accept a solution if it is not worse than the
current one or better than the current cost `LAHC_L` iterations ago.

## Why

The grouped tests end in basins that the SA cannot leave (108). A different acceptance dynamic might explore
differently.

## Expected effect

Neutral or better on the realistic suite; fewer bad basins.

## Implementation notes

A cost history ring of length `LAHC_L`, written after every decision. `LAHC_L` 0 = SA.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, r17, r19, r21, r22, seeds 16–19: `LAHC_L` 1000 +1.31% (t 6.2), 3000 +2.75%.
- **Verdict:** failed.
- **Lessons:** with ~12–20k iterations at judge level, LAHC converges too slowly; the SA schedule fits better.
