# 199 – Set partitioning over the three runs (pre-test)

- **Parent:** 032 (set partitioning over one run's pool), 193 (three independent runs)
- **Date:** 2026-11-24

## Idea

N ≤ 700: collect the routes of every new-best solution of the three runs of 193 and choose the cheapest subset that covers every customer exactly once (at most K routes).

## Why

The seeds of one instance differ by 0.4–0.9% (sd), and independent runs end in different groupings. 032 failed inside one run (t24 −0.03%), whose routes are all from one basin; the three runs of 193 come from different basins.

## Expected effect

−0.1% on N ≤ 700 if the routes of different runs fit together; probability about 10%.

## Implementation notes

Pre-test only: the prototype prints the routes of every new best (`POOL` lines), an offline exact search (`build/x189/sp.cpp`, depth-first with bounds and a time limit) solves the partitioning. The 33 instances of 195, seeds 2401–2403 (99 runs).
Rule, fixed before the run: the idea goes on to a solver version if the mean gain over the best of three is at least 0.10%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/pool.cpp`, offline search `build/x189/sp.cpp`, 60 s limit per instance).
- **Pre-test** (33 instances, seeds 2401–2403, 99 runs): mean gain over the best of the three runs **0.081%** (se 0.014, t −5.7), 89 of 99 runs gain, best single −1.05%. Per type: z13 −0.25, z15 −0.15, z14 −0.08, s13 −0.07, s15 −0.05, r14 −0.05, z11 −0.05,
  s11 −0.03, z12 −0.01, q12 −0.01. 14 runs hit the 60 s limit (their gain is a lower bound). Pool 785 routes on average.
- **Verdict:** failed by the pre-fixed rule (0.10% needed); no solver version of this form.
- **Lessons:** a partition of the routes of the three runs gains a little on every type and never costs; the pool only held routes of new bests. 200 looks at a denser pool under a realistic time limit.
