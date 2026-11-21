# 069 – Matrix in transparent huge pages

- **Parent:** 067
- **Date:** 2026-11-21

## Idea

On Linux, put the matrix in a 2 MB-aligned buffer with `madvise(MADV_HUGEPAGE)` before it is written, so a
6–16 MB matrix needs a handful of TLB entries instead of thousands. Decision-identical.

## Why

066: the judge is memory-bound on the big tests; 4 KB pages make every scattered matrix lookup a likely TLB
miss as well as a cache miss.

## Expected effect

Faster judge runs on N ≥ 800 if the judge kernel has THP in `madvise` or `always` mode; no effect otherwise.

## Implementation notes

`placeMatrix()` after `renumber()`; `D()`/`TT()` read a raw pointer `matp`. Byte-identical outputs locally
(t04, t24, g22).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `a923e99`, judge probe reverted in `47bb8a4`; code reverted.
- **Results:** judge times of the identical fixed-work run, 067 probe → 069 probe: 24 3.180 → 3.406 s, 21
  2.096 → 2.226, 23 1.228 → 1.311, 22 2.163 → 2.009, 19 1.182 → 1.136; small tests ±1%.
- **Verdict:** failed (no effect beyond noise).
- **Lessons:** the judge's timing noise on the big tests is about ±7% per run; THP either is off on the judge
  or does not help. A speed change must beat ~10% to be visible in one probe.
