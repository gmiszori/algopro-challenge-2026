# 174 – The old route is always a candidate

- **Parent:** 167 (old route and position first), 114 (candidate routes)
- **Date:** 2026-11-23

## Idea

In the recreate of the main loop, if a customer's old route still exists but is not among the routes of its
neighbours, add it as a candidate (scanned first, as in 167).

## Why

Found while testing 173: the old route is missing from the candidates in 1–19% of the reinsertions (t24 8.1%, u22a 4.6%,
t06 18.7%, v191 0.9%; seed 1). Part of this is a route emptied by the ruin, which is correct, but in 0.8–7.1% of
the reinsertions (t24 3.2%, u22a 2.2%, t06 7.1%) the route is still there and none of the 40 nearest neighbours is in it,
so the customer cannot go back. The stale marks of `candRoutes` are not the cause (fixing them changes the rate by at
most 0.6 points, t06).

## Expected effect

Small and harmless: −0.1%.

## Implementation notes

`HOMEADD` in build/x173/ml.cpp (not committed): `cand.push_back(oldRoute[c])` before the reordering of 167, hint
`oldPred[c]` if it is still in that route. `MARKFIX` gives every `candRoutes` call its own mark.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, not adopted (see the decision rule below).
- **Screens** (judge-level fixed work, against the release, negative = better):

| Data | Instances × seeds | Change | se |
|---|---|---:|---:|
| Stage 1 (selection, best of 6 variants) | 13 × 3 | −0.244% | 0.138 |
| Stage 2 | 13 × 6 | −0.048% | 0.148 |
| Stage 3 | 13 × 8 | −0.163% | 0.106 |
| New rural instances (h1–h6) | 6 × 8 | +0.063% | 0.197 |
| New instances of all types (n01–n16) | 16 × 10 | −0.117% | 0.085 |
| **All fresh data (without stage 1)** | 35 instances | **−0.085%** | **0.060** |

- **Other arms:** `MARKFIX` alone −0.185% (stage 1), +0.180% (se 0.124, stage 2); both +0.165% (se 0.136, stage 2).
- **Decision:** two rules were fixed in advance. First: rural set t ≤ −1.5 and stages 2 + 3 ≤ −0.05%: failed on the rural
  set (stages 2 + 3 −0.114%). Second, after a broader test: all fresh data t ≤ −2: failed (t −1.4).
- **Verdict:** partial: not adopted. The estimate is −0.085% ± 0.060, positive for the score in expectation but not
  shown; the effect is not specific to rural instances (the hypothesis that motivated the rural set).
- **Lessons:** stage-1 winners shrink again (−0.24% to −0.05%). Worth having as a candidate if more evidence turns up.
