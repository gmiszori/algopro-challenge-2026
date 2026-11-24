# 196 – Short anneals first, then the best continues

- **Parent:** 193 (three runs), 127 / 149 (halves), 025 (warm restart is worth its compute)
- **Date:** 2026-11-24

## Idea

k short complete annealings (share p of the search each, from the construction start), then the rest of the search continues from the best of them at a start temperature of `hot` × T0 (end temperature as before). The fleet trial runs
in the short annealings only. For N ≤ 700 this replaces the three runs of 193, for larger N the single run.

## Why

The basin (grouping, route count) is fixed in the first 20–25% of a run; the cost at 10% of a long run anti-correlates with the final cost, but the end cost of a complete short annealing measures the basin. The continuation keeps the
better basin and its compute is not lost (025).

## Expected effect

Types with a large seed spread (13, 15, 24, 19): −0.2 to −0.5%; compute-bound types (20, 22, 17) about 0 or worse.

## Implementation notes

Prototype with macros KS (k), PS (p), HOT, in `build/x189/`. Variants (k, p, hot): 2 .2 .1 | 3 .15 .1 | 3 .2 .1 | 2 .25 .1 | 3 .15 .3 | 3 .15 .03 | 4 .12 .1.
Stage 1 (fixed work, seeds 2201–2204): small set = the 33 instances of 195 against 193; large set = gen2 and gen7 without r14, q18a–c, q23a–c, s24a–c (22) against the single run. Rule, fixed before the run: per set the best variant goes on if
its mean ≤ −0.10% and t ≤ −2. Confirmation on new instances (gen11 for small N, a new set gen12 for large N) and new seeds: t ≤ −2 pooled and no type worse with t ≥ 2. A gain on one set only is used for that N range only.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
