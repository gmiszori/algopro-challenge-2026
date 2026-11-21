# 067 – Renumber customers along a nearest-neighbour tour (matrix locality)

- **Parent:** 066 (and 015, 031)
- **Date:** 2026-11-21

## Idea

After reading the input, relabel the customers internally in the order of a nearest-neighbour tour from the
depot (by d), permute the matrix and all per-customer arrays accordingly, and map the ids back on output.

## Why

066: the judge is memory-bound on the big tests (relative speed 0.71× on N = 25 down to 0.44× on t24). In the
input order, neighbours in a route have unrelated indices, so `mat[prev][c]`, `mat[c][next]` and the
propagation legs hit scattered cache lines of a 6–16 MB matrix. After renumbering, the customers of a route have
nearby indices, so their entries lie near the diagonal and share lines and pages (TLB).

## Expected effect

Same search per unit of work (pure relabeling, only tie-breaks and random picks change), more work per second on
the judge for the big tests. Neutral on the M5 (large caches).

## Implementation notes

`renumber()` at the end of `readInput()`, O(N²) plus one matrix copy (a few ms on t24). `RENUMBER` = 0 is
decision-identical to the old code (checked byte-for-byte with `FIXED_ITERS` 3000). Output verified with
`tools/analyze.py` on t04, t18, t24, g22.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `b9d2693`. Judge probe (as 066, `FIXED_ITERS` 8000): `56a9c65`, reverted in `611f7fb`.
- **Results:** judge work rate (weighted work of the identical local run / judge time), 066 probe → 067 probe:
  test 6 168 → 169 M/s (+1%), 12 153 → 163 (+6%), 18 146 → 155 (+7%), 24 171 → 223 (**+30%**); judge time of
  tests 21 and 23 −22%, sum over tests 13–25 −13%. Locally t24 only +6%. Quality per unit of work (fixed-work,
  judge level, seeds 16–35, vs TEMP_FACTOR 18 base): pooled +0.04% (se 0.10, t 0.4), no test beyond |t| 1.9.
- **Verdict:** worked (more judge compute on the big tests at no cost in search quality).
- **Lessons:** the judge's cache, not its clock, is the limit on the big tests; local timings cannot show this,
  only judge probes with a fixed amount of work can. Further locality work (smaller matrix entries, e.g. 4-byte
  {d, t} as uint16 where they fit) may pay the same way.
