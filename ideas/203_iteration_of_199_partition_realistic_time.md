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

- **Commit:** none (prototype `build/x189/pool2.cpp` with PE 0; plan `0478634`).
- **Pre-test** (99 runs): 0.1 s −0.043% (se 0.010, t −4.5), 0.3 s −0.046% (t −4.6), 5 s −0.053% (t −5.4); timeouts 54 / 41 / 34 of 99.
- **Verdict:** failed as an adoption rule (199); the remaining gain is about 0.04% on N ≤ 700, i.e. about 0.02–0.03 points of the total. For the user's decision; nothing adopted.
- **Added later, same runs and pool, 60 s:** −0.062% (se 0.010, t −6.3), 15 of 99 at the limit.
- **Lessons (corrected):** the first version of this line said that the 0.081% of 199 was mostly search time; that had not been measured. On these runs 60 s give 0.062% and 0.1–0.3 s
  0.043–0.046%, so search time is worth about 0.016–0.019%. The rest of the distance to 199 (other seeds, other prototype) is within its error (se 0.014).
