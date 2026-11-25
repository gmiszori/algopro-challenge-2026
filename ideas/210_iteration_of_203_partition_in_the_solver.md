# 210 – Partition of the runs' routes, in the solver (N ≤ 700)

- **Parent:** 199 / 203 / 206 (offline: −0.043%, −0.038%)
- **Date:** 2026-11-25

## Idea

After the three runs the routes of their new bests (last 70% of each run) are combined by an exact partition search (best-first by cost per customer, share lower bound). Time limited: 0.12 s taken from the last run, at most 40 million counting
steps (0.04 s on the M5, about 0.1 s on the judge), never past the search end. Only a cheaper, valid solution replaces the best run.

## Why

The only effect that came out negative in every sample. Its earlier rules (0.10% / 0.05% mean) were missed, but the user asked for small steps and points, so a new solver version is measured against a new rule on fresh data; the size of the gain was
known to be about 0.04%.

## Expected effect

About −0.03% on N ≤ 700 net of the 0.12 s, about 0.02 points (types 11–15; types 1–10 almost nothing).

## Implementation notes

Prototype `build/x189/spv.cpp`. Fixed work, 49 instances (33 of 195 and gen11), seeds 3601–3616, 784 runs of the variant and of the release (`rst`), plus y01–y10 (160 runs), one look.
A run-to-run comparison has se 0.03%, so the gain is taken inside the variant's own run (cost before against after the partition) and the 0.12 s (1.2% of the search) is charged with the measured compute elasticity 0.45% per doubling = 0.008%.
Rule: gain inside the run ≤ −0.03% with t ≤ −5, gen11 ≤ −0.02%, no instance made worse (it cannot be); the direct pairs (variant − release) must not be worse than +0.05% pooled; y01–y10 no change worse than +0.01%. Then port (below 100,000 bytes),
ASan / UBSan, fuzz 40 of 40, time check; five submissions (totals only).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
