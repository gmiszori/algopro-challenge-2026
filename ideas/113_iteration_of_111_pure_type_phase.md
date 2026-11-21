# 113 – Pure-type early phase

- **Parent:** 111
- **Date:** 2026-11-21

## Idea

Until the search fraction `PURE_END`, the construction and the reinsertion put a customer only into routes of
its own type (rural or urban, by the route's first customer). After that, mixing is allowed.

## Why

The good basins of the village instances have type-pure routes (109). 111 only made the start pure; here the
search optimises pure routes first.

## Expected effect

Fewer mixed routes with many rural customers; fewer bad basins.

## Implementation notes

A global `purePhase` checked in `construct` and in `reinsert`'s scan, switched off at `PURE_END`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, five grouped instances, seeds 1–8: `PURE_END` 0.2 −0.18% (t −0.5),
  0.4 +0.52%, 0.7 +0.64% (x19b +1.9%). v192 seed 5 alone went 36.09 → 33.16M, but other seeds got worse.
- **Verdict:** failed.
- **Lessons:** the pure constraint removes useful mixed routes (x19b, x19e). Measuring while screening this showed
  the real lock (114): village customers see only ~3 candidate routes.
