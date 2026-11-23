# 162 – Cluster block move

- **Parent:** 114
- **Date:** 2026-11-23

## Idea

With probability `BLOCK_P` (0.05) an R&R iteration is a block move instead of a normal ruin and recreate:
- **ruin:** seed = `seedCustomer()`; the cluster is the seed plus its nearest neighbours (in `nbr` order) while
  d(s, j) + d(j, s) ≤ `BLOCK_F` (3) × that of the nearest neighbour, at most `BLOCK_MAX` (15) customers;
- **recreate as a unit:** for each of up to `BLOCK_CAND` (10) candidate routes (the routes of the cluster's
  neighbours, except the single route the whole cluster came from), the whole cluster is inserted into a copy of
  the route (cheapest insertion one at a time, the seed first, then the most active days first); a new route is
  tried too if the fleet allows; the cheapest result replaces its route;
- then the normal threshold acceptance and undo.

## Why

The grouped / village type (test 19) and the K-limited tests (21, 12, 7) are where the leader's typical draw is
ahead of ours (2026-11-22 comparison). On the village type the runs fall into bimodal basins fixed early (108):
whole villages sit on the wrong route. One-at-a-time reinsertion cannot move a village: the first customer moved
to another route pays the full detour to the village and goes straight back. Inserting the whole cluster as a
unit pays the detour once. No earlier idea did this: 115 filled strings into routes, 109 purged mixed routes,
131/161 re-solved route groups.

## Expected effect

Locally at judge-level fixed work: grouped / village proxies (g19, v191, x19a) and K-capped g21 −0.2 to −0.5%,
other types neutral. On the judge +0.05 to +0.2 points (tests 19, 21, 11, 16, 23, 25).

## Implementation notes

`blockRuin`, `blockFill`, `blockRecreate` before `ruinAndRecreate`; the draw `BLOCK_P > 0 && urand() < BLOCK_P`
consumes no random number when off, so `BLOCK_P` 0 is decision-identical. The candidate route is copied
(`GRoute g = cur[ri]`, counted as work), `touch()`ed before it is replaced; a new route goes through
`openRoute`. No early abort (`lbRest`) in the block branch. Debug counters: tried / lowered the cost / new best.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commits:** `29c3335` (code, `SEARCH_END` 10.0), `000a512` (the same on the 9.9 s release, A/B arm B);
  reverted in the next commit.
- **Checks:** `BLOCK_P` 0 byte-identical to the base (`FIXED_ITERS` 5000: g19, t06, t12, t24); `CHECK_REBUILD` at
  `BLOCK_P` 0.2 no mismatch, outputs feasible. Per run (t24 / g19, judge-level work): 1113 / 1813 block moves,
  98 / 121 lowered the cost, 6 / 5 new bests; iteration counts unchanged (cheap).
- **Local smoke** (judge-level fixed work, mean of seeds; positive = worse): g19 −0.5% (3), g21 −0.4% (3),
  t12 −0.6% (2), v191 +0.1% (3), x19a +0.8% (3), u22a +0.45% (2), t24 +0.9% (6, t ≈ 1.6).
- **Judge A/B** (2026-11-23, alternating, total score only; per-test results not used):
  - release `37b2ac3`: 94.77, 94.32, 94.45, 94.38, 94.12, 94.32, 94.68 → mean **94.43**;
  - block move `000a512`: 93.78, 94.51, 94.45, 93.93, 94.47, 94.63, 94.99 → mean **94.39**;
  - difference −0.04 (se 0.18). The first attempt (`29c3335` vs `f166d39`) was voided: the judge's timing
    changed and both arms timed out on every test at 10.0 s.
- **Verdict:** failed (neutral; reverted for simplicity).
- **Lessons:**
  - Moving clusters as a unit is accepted often enough to matter locally but does not change the judge total:
    the bimodal basins of the grouped type are not (only) clusters on the wrong route, or the one-at-a-time
    search reaches the same moves through string ruins.
  - Draw sd on the judge today 0.22 (A) / 0.41 (B): 7 draws per arm resolve only ≈ 0.36 points (2 se).
