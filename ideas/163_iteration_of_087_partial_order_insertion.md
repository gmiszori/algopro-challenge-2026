# 163 – Partial-order insertion

- **Parent:** 087 (insertion slots), 031
- **Date:** 2026-11-23

## Idea

Only pairs of customers with a common day have an order that matters, so a route is a partial order, not a
sequence. When c is inserted, customers next to the position that share no day with those between them and c may
cross c (the other days do not change, only c's slot on the shared days). After the cheapest position is chosen,
greedy crossings with a lower cost are applied in both directions.

## Why

24–57% of the adjacent pairs of our final routes never share a day (t18 57%, r19 38%, u22a 35%, t24 24%), with
2–7.5 rarely visited customers between two frequent ones. A frequent customer's insertion is overpriced because
its side of every rare customer is fixed by one arbitrary linear order.

## Expected effect

The sum of the insertion costs falls by a few percent; pooled cost −0.2% or better on the fixed-work screen.

## Implementation notes

`flexSlots(r, c, p, slot)` before `insertCustomer`: a blocking mask of the days of the customers that stay, crossing
allowed if the customer's days miss the mask, cost from `fastSlot` at the current τ (skipped unless `FAST_OK`).
Only `r.seq` is permuted; the day sequences of the other days stay. Checked with `CHECK_REBUILD`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (tested on a copy of `37b2ac3`; not merged).
- **Results:** 3–16% of the insertions improved, the insertion costs fell by 0.3% (t24), 1.1% (u22a), 1.4% (r19),
  2.7% (t18). Fixed-work judge-level screen, 11 instances × 6 seeds: pooled −0.01% (se 0.12, t −0.1); best u17a
  −0.83% (se 0.46), t18 −0.10% (se 0.04), worst u20a +0.52% (se 0.27).
- **Verdict:** failed (neutral).
- **Lessons:** the restriction is real but the search already works around it (string ruins take the rare
  customers along, frequent-first recreate orders place them afterwards). Cheaper insertions do not mean a better
  final cost.
