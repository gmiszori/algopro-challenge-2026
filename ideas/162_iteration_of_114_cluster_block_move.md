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
