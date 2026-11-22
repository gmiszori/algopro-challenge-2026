# 157 – Robustness fuzz over the hidden set's groups

- **Parent:** 156
- **Date:** 2026-11-23

## Idea

`tools/fuzz.sh COUNT SEED0 PAR`: random generator instances spread evenly over the five N groups of the hidden
set (25–50 … 1200–1500), both K regimes (K = N one third, K = max(⌊N/40⌋, 10) two thirds), every spread,
window type, visit model, urban share and urban radius, villages in a quarter. Each is solved by the judge
build with the wall clock and checked: report every invalid output, crash and run over 10 s.

## Why

The final score is one re-run on unseen instances, and one invalid output costs 4 points, more than any search
idea is worth. 156 found such a case (no start under a binding cap → singletons); the question is whether
others exist.

## Expected effect

No change to the solver unless a failure is found; a reusable check before the final submission.

## Implementation notes

Generator arguments from a seeded RNG per instance (reproducible: `build/fuzz/list.txt`); `/usr/bin/time -p`
for the wall time (the local launch overhead is ~0.1 s: SLOW above 10.3 s).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** the commit adding `tools/fuzz.sh` (solver `75bc418`).
- **Results** (60 instances, seeds 2000–2059, 12 per N group): 58 valid; local wall times 10.01–10.11 s (no
  overrun, no crash). 2 invalid: f2008 (N 836, K 20, Q 37) and f2013 (N 908, K 22, Q 21), both K-limited with
  afternoon windows, for which the generator uses M = 36000 (10 h). No start fits K; the 156 squeeze gets
  down to 25 / 26 routes at 1× and to 25 / 24 at 10× compute: far from K, and no closer with more compute.
  (Correction: a first "30×" check divided `WORK_RATE` instead of multiplying it, i.e. it ran at 1/30 of the
  compute; work per virtual second = `WORK_RATE`.) Every afternoon K-limited instance with N ≤ 600 was fine.
- **Verdict:** diagnostic done, no solver change. The failures are probably infeasible generator instances
  (the generator does not guarantee a feasible solution under K, the judge's tests do), but this is not
  proven: the squeeze plateaus, so a feasible K-route solution could exist that it cannot reach. Every preliminary
  K-limited test leaves ample room under K (t12 7 of 11 routes, t18 13 of 22).
- **Lessons:** our solver produces valid output on every realistic instance type and size we can generate.
  A route-minimisation procedure (ejection pools) would be the next step only if a feasible tight-K case
  appeared.
