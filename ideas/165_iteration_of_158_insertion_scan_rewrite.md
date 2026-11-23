# 165 – Insertion scan rewrite

- **Parent:** 158, 099 (slot caches), 095 (neighbour positions first), 145 (bound before propagation)
- **Date:** 2026-11-23

## Idea

An exact rewrite of the insertion search, from a fresh line profile (an oracle that knows the route's best cost in
advance would save 30% of the slot evaluations and 50–80% of the delay propagation):

1. The scan of a route starts at the neighbour of c that made the route a candidate (positions p0..m, then
   0..p0−1) instead of at position 0, so the bound is tight early. One scan, no second evaluation (unlike 095).
2. `fastSlot` gets the remaining budget of the position: no propagation if the distance cost alone exceeds it, and
   the propagation stops once it does. The partial value is cached as a lower bound (`FAST_LB`).
3. The day slots of a position are running byte sums (3 vector additions per customer) instead of a loop over the
   shared days; a loop over the bits only for customers on at most 3 days.
4. The own-lateness break (126) is checked only after a slot where c itself is late.
5. The slow path (later τ) starts from the fast costs as lower bounds, stops the other days' lateness sum at the
   budget, and the stops before the slot use the closed form (098).
6. Insertions and removals re-simulate only the changed part of a day (`simulateDayPart`).
7. Packed demands (`efm`) and customer records (`cust`), 32-bit arithmetic in `fastSlot`.

## Why

144: 2× compute is worth about −0.5% cost (≈ +0.6 points); no search change has helped since 139/153.

## Expected effect

Same decisions up to ties; 15–35% less time on the big tests.

## Implementation notes

Checks: `CHECK_REBUILD`, `CHECK_FAST`, `CHECK_PRUNE`. A route-day is limited to 249 stops (byte counters; M / V ≤ 156
in the tests).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `74960f2` (code; the tab indentation is `a1e193d`), probes `391b6be` (new) and `b240736` (old), both
  `FIXED_ITERS` 8000, normal build restored in `2830fbf`.
- **Checks:** `CHECK_FAST` + `CHECK_REBUILD`, `CHECK_PRUNE` (now compares costs only: near-ties depend on the scan
  order) and an UBSan + `_GLIBCXX_ASSERTIONS` build: no mismatch or error on t04, t06, t12, t18, t24, u22a, r19.
  Not decision-identical: with a different scan order near-ties pick other positions, so costs differ on many tests.
- **Local time** (M5, `FIXED_ITERS` 15000, user time new / old): t12 0.95, t18 0.86, t24 0.72, u22a 0.82, r19 0.85.
- **Judge probes** (time new / old): geometric mean 0.871 on tests 6–25, 0.853 on tests 11–25, total 0.860; faster
  on 19 of 20 (test 22 1.00, test 24 0.72, worst otherwise 0.96). On the 5 tests with identical cost (7, 8, 10, 11, 12): 0.901.
  Probe scores 91.77 (new) and 91.70 (old).
- **Judge, normal build:** 94.55 and 94.99 (2 draws; release before: 7-draw mean 94.43, sd 0.23); judge times
  9.901–9.905 s. Two draws cannot resolve a gain of this size.
- **Local clean runs** (9.9 s): t24 207.36M and 207.39M (idea 162's run 209.45M), t12 25.27M and 25.37M (25.29M), t18 70.17M and
  70.20M (70.19M), t06 34.291M twice. The first run lost t06, t12, t18 and t24 to the 11 s guard: launch overhead of a
  fresh binary; rerun fine.
- **Verdict:** worked (speed, confirmed on the judge); the score effect is expected at about +0.1 and not measurable.
- **Lessons:** starting the scan at the neighbour and a budgeted `fastSlot` were worth most. The source had grown to
  106 KB (limit 100 KB): tabs instead of 4 spaces brought it to 94 KB without touching a comment.
