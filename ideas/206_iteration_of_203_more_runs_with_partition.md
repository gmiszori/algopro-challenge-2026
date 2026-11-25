# 206 – More, shorter runs with a partition of their routes (N ≤ 700)

- **Parent:** 203 (partition at 0.1 s: −0.043%, t −4.5), 194 (`RESTARTS` 2–6)
- **Date:** 2026-11-25

## Idea

Partition the routes of the new bests (second 70% of each run) of R independent runs, R 3 / 4 / 5 / 6, with 0.1 s of search. More runs give more different routes to combine.

## Why

199 / 203 lost the gain mostly to a pool of only three runs. The user asked for small steps; 203 alone failed its rule, so this is a new version measured on fresh data with a smaller bar fixed before the run.

## Expected effect

−0.03 to −0.08%; probability that the rule is passed about 30%.

## Implementation notes

Pre-test offline (`build/x189/pool2.cpp`, `RESTARTS` macro, `sp2` 0.1 s), 33 instances, seeds 3201–3206, 198 runs per R, baseline = R 3 without partition. The 0.1 s is not charged here (about 1% of the search, +0.006%).
Rule: the R with the lowest mean goes on if its mean ≤ −0.05% and t ≤ −2.5. Then a solver version (time charged, node limit), confirmation on new seeds and gen11 (at least 780 pairs): mean ≤ −0.03% and t ≤ −2.5, gen11 ≤ 0,
no type worse with t ≥ 2.5, types 1–10 not worse than +0.02%, size below 100,000 bytes, ASan and fuzz clean. Then one probe submission.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
