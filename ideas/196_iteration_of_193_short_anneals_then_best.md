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

- **Commit:** none (prototype `build/x189/sh.cpp`, macros ZK / ZP / ZH = k / p / hot; plan `5d5ee82`).
- **Stage 1** (seeds 2201–2204, fixed work, 1760 runs). Small set (33 instances, 132 pairs, against 193): s7 (k 4, p .12, hot .1) −0.116% (se 0.072, t −1.6), s2 −0.055, s6 −0.055, s3 −0.036, s5 −0.026, s1 +0.074, s4 +0.173.
  Large set (22 instances, 88 pairs, against the single run): s4 +0.122% (t +1.2), s3 +0.243, s7 +0.259, s2 +0.278, s6 +0.288, s5 +0.293, s1 +0.322 (t +2.1 to +3.4 for all but s4). Smoke runs of one seed (s13b −2.3%) did not hold.
- **Verdict:** failed: no variant meets the rule (≤ −0.10% and t ≤ −2) on either set; no confirmation run. The s7 mean is carried by z12 (−0.73%, t −1.6).
- **Lessons:** on N ≤ 700 the continuation is about as good as 193's three full runs; on larger N the basin choice by a short annealing costs more than it returns, worst on the urban many-window types (u22 +1.1%).
