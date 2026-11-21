# 111 – Type-pure construction

- **Parent:** 110
- **Date:** 2026-11-21

## Idea

The constructions build type-pure routes: a customer is inserted only into routes whose first customer has
its type (rural or urban). `PURE_START` 1: all constructions are pure and compete on cost; 2: the last one is
forced as the start.

## Why

The good basins of 109 have pure routes; perhaps the SA keeps the structure of a pure start.

## Expected effect

Fewer mixed routes with many rural customers at the end; fewer bad basins.

## Implementation notes

An optional flag of `construct`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work on five grouped instances, seeds 1–8: `PURE_START` 1 +0.09%, 2 +0.56%
  (v192 +1.5 / +2.7%).
- **Verdict:** failed.
- **Lessons:** the basin is decided by the random path of the hot phase, not by the start structure.
