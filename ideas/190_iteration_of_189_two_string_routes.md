# 190 – Strings from two routes (one large replication)

- **Parent:** 189 (the remaining knobs after 179)
- **Date:** 2026-11-24

## Idea

`STR_ROUTES` 3 → 2: the string ruin cuts strings from up to two routes instead of three, so each string is longer (k / 2 instead of k / 3).

## Why

Stage 2 of 189 gave −0.068% (se 0.057, t −1.19): too small for that test, but the same sign as stage 1 (−0.146%).

## Expected effect

About −0.05% (after shrinkage), +0.05 points at most. Power of this test for −0.07% about 65%, for −0.05% about 40%.

## Implementation notes

Fixed work as in 189; only the new seeds 641–680 count (23 instances × 40 seeds = 920 pairs; expected se about 0.03%). Stages 1 and 2 of 189 are not added.
Rule, fixed before the run: adopt if the pooled t ≤ −2 and none of the sets gen2 / gen7 / gen8 is worse with t ≥ 2; otherwise dropped for good, no further seeds. This is a second test of the same variant
(disclosed): the chance of a false pass over the two tests is about 5%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-DSTR_ROUTES=2` on `4a079ad`; plan `f559601`). All 1840 runs feasible.
- **Result** (seeds 641–680, 920 pairs): −0.036% (se 0.028, t −1.29); gen2 −0.101 (t −2.2), gen7 +0.027 (t +0.5), gen8 −0.020 (t −0.5). The bar (t ≤ −2) is missed; gen2 alone is not evidence (chosen afterwards).
- **Verdict:** failed, dropped for good as fixed before the run.
- **Lessons:** the estimate shrank with every fresh stage: −0.146 → −0.068 → −0.036%. An effect of that size is worth about 0.03 points.
