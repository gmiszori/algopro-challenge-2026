# 169 – Prefetch the matrix column of an insertion

- **Parent:** 066 (judge speed probe), 167 (release)
- **Date:** 2026-11-23

## Idea

At the start of `bestInsertImpl`, software-prefetch the matrix entries from the route's stops to c
(`mat[seq[i] · n1 + c]`): all stops when the route has at most 64, else 16 stops around the start of the scan.

## Why

Every evaluated slot reads d/t(prev, c), a column access: one cache line per stop of the route. The addresses are known
before the scan. The judge is memory-bound on the big tests (066); software prefetching has never been tried. 070
(transposed matrix) was neutral on the judge, but it cost a second matrix; a prefetch costs nothing but instructions.

## Expected effect

Decision-identical; a few per cent less time locally and, if 066 still holds, more on the judge.

## Implementation notes

`PREFETCH` 0 = off. Local screening of the variants (`FIXED_ITERS` 12000, 10 instances × 5 seeds, user time, against
167): 1 window only 0.987, 2 all stops 0.978 (t18 1.020), 3 hybrid 0.978 (per instance 0.961–1.002), 4 hybrid plus the
next candidate route's headers 0.979. Variant 3 is the one implemented, before any judge measurement.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Judge:** _pending_
