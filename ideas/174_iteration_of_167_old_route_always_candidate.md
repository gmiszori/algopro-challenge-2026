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

- **Commit:** `99fe782` (screened as a patched copy before).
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
- **Second step (user's decision, 2026-11-23): judge A/B.** Code `99fe782`, release `73bfb41`; alternating, total score
  only. Rule fixed before the first draw: first planned as 10 draws per arm;
  before any draw the user limited it to 30 minutes, so as many B, A pairs as fit, adopt if the mean of 174 is higher. This
  cannot prove an effect of 0.1 to 0.15 points.
- **Checks of `99fe782`:** identical to the screened `ha` at fixed work (t24, g23, v191, seed 7); `HOMEADD` 0 identical to the
  release. `CHECK_PRUNE` aborts on some t24 seeds with and without 174: rounding of a zero-cost insertion (2e-9 on a
  route of 1e7); with that tolerance 80 of 80 runs (5 instances, 8 seeds, both arms) pass and are feasible. Fuzz 40 instances
  (seed 1740): 39 OK; f1769 (N 1212, K 30, afternoon) gets no feasible solution from the release either (8 of 8 seeds, both arms), the type
  of 157.
- **Local run of `99fe782`** (`results/log.csv`, one run per test): t04 equal, t06 34.333M (release run 34.287M), t12 25.667M
  (25.280M), t18 70.160M (70.186M), t24 209.466M (208.142M); sum of scores 4.766 (4.809): worse, one noisy run.
- **Judge A/B result** (2026-11-23 23:07–23:30, 5 pairs, order B, A):
  - release `73bfb41`: 93.95, 94.92, 94.91, 94.55, 95.23 → mean 94.71 (sd 0.49, median 94.91);
  - 174 `99fe782`: 94.99, 94.35, 94.82, 94.90, 94.70 → mean 94.75 (sd 0.25, median 94.82);
  - difference +0.04 (se 0.25); 174 won 2 of 5 pairs and has the lower median; the lead comes from the 93.95 draw.
  - no time limit or wrong answer, judge times at most 9.906 s. Submission after the decision: 95.04 (not part of the A/B).
- **Verdict:** adopted by the rule fixed in advance (higher mean), but the A/B shows no difference. The local estimate is
  −0.085% (se 0.060), not significant.
- **Lessons:** stage-1 winners shrink again (−0.24% to −0.05%); 5 pairs on the judge have se 0.25 and cannot resolve a 0.1-point
  idea. `CHECK_PRUNE` needs a tolerance relative to the route cost.
- **Third local test (user's decision, rule fixed before the run, 2026-11-24):** 174 against the release (`HOMEADD` 0), 35 instances
  (the 13, h1–h6, n01–n16) × fresh seeds 201–222, judge-level fixed work. Only this new data decides: 174 stays if its pooled
  mean is below 0, otherwise the release is restored. No extension.
  - **Result** (1540 runs, 22 min): pooled −0.073% (se 0.043, t −1.7): below 0, so 174 stays by the rule. 21 of 35 instances are
    better; largest gains g23 −0.74%, u17a −0.56%, n05 −0.51%; largest losses n10 +0.62%, v191 +0.32%.
  - Not part of the rule, only for the size: the earlier fresh data (−0.085%, se 0.060) and this set together give about −0.077%
    (se 0.035); the same instances are partly in both.
