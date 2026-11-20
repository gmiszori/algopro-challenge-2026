# 038 – Diagnostic: what do classical VRP moves find in our final solutions?

- **Parent:** 031 (code of `b95b8ac`)
- **Date:** 2026-11-20

## Idea

Question the core of the search: the R&R only removes customers and reinserts them one by one at the cheapest
position. Moves that need several coordinated changes are hard for it: reversing a segment (2-opt), moving a
string of customers as a block (Or-opt), exchanging the tails of two routes (2-opt*). Before building any of
them into the search, measure the blind spot: after a normal 10 s run, apply exact first-improvement local
search with these three moves to the final best solution (no time limit, `routeCost` as the exact evaluator,
repeated passes until no move improves) and report the gain per move type.

## Why

- km is ~50% of the cost on t06/t12/t18/t24 (analyze.py: D/Df ≥ 1.5 on most car-days), so the order of the
  master sequence matters on every day it runs.
- The search is compute-bound on big tests and basin-bound on t12/t18 (025, 037): if a classical move finds
  a lot in the final solution, the basin is partly an artefact of the neighbourhood, and an LS phase is a
  structural lever. If it finds nothing, the R&R neighbourhood is complete for these moves and the gap is
  elsewhere (route composition / day structure).

## Expected effect

Unknown, that is the question. Decision rule: gain ≥ 0.3% on at least two of t12, t18, t24, g19 → build the
moves into the search (as a periodic LS on the touched routes or on the best, with a fast evaluator).
Otherwise record the neighbourhood as complete and look elsewhere.

## Implementation notes

- Non-EVAL only: environment `POLISH=1` calls `polishDiagnostic(out)` after `ruinAndRecreate` in `solve()`.
- Per route: 2-opt over all i < j; Or-opt for segment lengths 1–3, both orientations, every position in the
  same route; inter-route 2-opt* over all route pairs and all cut pairs. First improvement, exact
  `routeCost` (INF if infeasible). Passes repeat while anything improves (max 20). Print the cost after each
  pass and the gain per move type.
- Seed 1, t06, t12, t18, t24, g19; output checked with `build/checker`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `1256b5a` (`POLISH`, non-EVAL), reverted in `beef384`.
- **Results:** seed 1, normal 10 s run, then the exact polish until no move improves (all outputs feasible):

| Test | After R&R | After polish | Gain | 2-opt | Or-opt | 2-opt* | Polish time |
|------|------:|------:|------:|------:|------:|------:|------:|
| t06 | 34,284,383 | 34,284,383 | 0.000% | 0 | 0 | 0 | 0.1 s |
| t12 | 25,271,289 | 25,269,712 | −0.006% | 0 | 1,577 | 0 | 1.9 s |
| t18 | 70,805,282 | 70,799,511 | −0.008% | 2,955 | 814 | 2,003 | 8.5 s |
| t24 | 216,273,301 | 215,964,462 | −0.143% | 59,343 | 36,828 | 212,668 | 19.1 s |
| g19 | 28,901,319 | 28,898,247 | −0.011% | 834 | 2,239 | 0 | 7.8 s |

- **Verdict:** failed (no blind spot: below the 0.3% threshold everywhere; t24's 0.14% is the known lack of
  compute, a few more seconds of R&R give more).
- **Lessons:** the final R&R solutions are local optima for 2-opt, Or-opt (1–3) and 2-opt*. The sequence
  inside the routes and the route tails are not where the gap to G is; it must be in the global structure
  (which customers share a route, how many routes, which days the routes run).
