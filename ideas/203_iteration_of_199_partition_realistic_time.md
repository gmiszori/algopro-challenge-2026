# 203 – Set partitioning of the new-best routes, realistic time

- **Parent:** 199 (gain 0.081% at 60 s, rule 0.10% not met)
- **Date:** 2026-11-25

## Idea

The partition of 199 (routes of the new bests of the three runs) with a search of 0.1 s and 0.3 s, as a solver would have.

## Why

199 was judged on 60 s of search. The method would only be useful if the small-pool search finishes in a fraction of a second; 200 showed that denser pools do not.

## Expected effect

About −0.05% on N ≤ 700 (about 0.04 points of the total).

## Implementation notes

Offline, the 33 instances of 195, seeds 2601–2603 (99 runs), the prototype of 200 without the periodic snapshots (PE 0). Evidence for the user's decision only: 199 failed its rule, so nothing is adopted here.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
