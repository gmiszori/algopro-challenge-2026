# 180 – How tight must K be before we fail? (diagnostic)

- **Parent:** 157 (robustness fuzz)
- **Date:** 2026-11-24

## Idea

For every K-limited fuzz instance, measure how tight K is and compare it with the validity of our output. Tightness = routes that a
simple heuristic (Clarke-Wright per day, no consistency, no waiting) needs on the worst day, divided by K. Waiting can be left out:
lateness is only a cost, so a late departure removes it, and only the load and the no-wait duration bind. The assignment bound per
day (proven lower bound on the routes) is computed as well, to see whether an instance is provably infeasible.

## Why

f1808 (2026-11-24 fuzz) and f1769, f2008, f2013 (older fuzzes) end without a valid solution. A zero test costs 4 points, so it matters
whether such instances can appear in the hidden set (the judge guarantees feasible ones).

## Expected effect

Diagnosis only. Either the failing instances are provably infeasible, or they are tight beyond anything the official tests show.

## Implementation notes

Tools in build/x179 (not committed): klb.cpp (assignment bound), cw.cpp (Clarke-Wright per day), kl.sh (all K-limited fuzz instances).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (diagnosis, solver `80942e2`; the outputs of older fuzz instances come from older versions).
- **Bound:** not infeasible by the assignment bound (worst day 41–58% of K·M on f1808, f1769, f2008, f2013; 18–19% on t12 and t18).
  The bound is weak, so this proves nothing either way.
- **Tightness** (123 K-limited fuzz instances, tightness = heuristic worst-day routes / K):

  | Tightness | Instances | Invalid |
  |---|--:|--:|
  | < 0.5 | 102 | 0 |
  | 0.5–0.8 | 16 | 0 |
  | 0.8–0.9 | 3 | 2 (f1769, f2013) |
  | ≥ 0.9 | 2 | 2 (f2008, f1808) |

  The two local official K-limited tests: t12 4 of 11 (0.36), t18 7 of 22 (0.32). All four failures have M = 36000, N 802–1212 (from
  their headers); whether a consistent solution exists there is unknown (f1808 needs 21 routes on a single day with the
  heuristic, K = 20).
- **Verdict:** no change. The failures start above 0.8, the official tests we can see are at 0.3–0.4. Risk of a hidden test there: low,
  not zero (only two local official K-limited tests).
- **Lessons:** judge the fuzz failures by this tightness, not by the count of invalid outputs.
