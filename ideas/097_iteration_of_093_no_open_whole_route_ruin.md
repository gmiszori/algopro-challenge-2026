# 097 – No new route after a whole-route ruin

- **Parent:** 093 (and 072)
- **Date:** 2026-11-21

## Idea

The whole-route ruin (25% of the moves) empties a route, and its recreate may simply open a new route for those
customers. With probability `RR_NOOPEN`, that recreate now runs with the route cap at the live route count, so
the customers have to go into the other routes.

## Why

093: a structural move has to be protected from the cheapest repair. Reopening a route undoes the whole-route
ruin.

## Expected effect

More fleet reductions during the search, on the fee-heavy types.

## Implementation notes

`ruinWholeRoute` is set by the ruin. The cap is `min(routeCap, liveRoutes())` during the recreate and is restored
afterwards. If no feasible insertion exists, the move is rejected.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** realistic suite, seeds 16–25, vs `rc093`.
  - `RR_NOOPEN` 1: −0.04% (se 0.11, t −0.4). Per test: r14 −0.6%, t24 −0.5%, r17 +0.3%, r22 +0.2%.
  - `RR_NOOPEN` 0.5: +0.15% (se 0.17). Per test: r19 +1.1%, r20 +0.5%, r22 −0.6%.
- **Verdict:** failed (noise, with high variance).
- **Lessons:** whole-route ruins already lead to redistribution: the fallback of opening a route is rarely
  what makes them fail.
