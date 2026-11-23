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

- **Commit:** `c558de9` (`PREFETCH` 1); probes `4ee5845` (off) and `fa5ef1d` (on), both `FIXED_ITERS` 8000; normal
  build `8736c07`; reverted in the next commit.
- **Checks:** byte-identical outputs on / off (`FIXED_ITERS` 8000, seed 3: t04, t06, t12, t18, t24, u22a, r19);
  `_GLIBCXX_ASSERTIONS` build clean on t24 and u22a.
- **Local time:** 0.978 (see the implementation notes).
- **Judge probes** (time on / off): geometric mean 1.002 (se 0.009) on tests 6–25, 10 of 20 faster; 1.001 (se 0.013) on
  tests 11–25; total 1.000; all 26 costs identical.
- **Judge, normal build:** 95.04 (one draw, max time 9.905 s). The decisions per iteration are those of 167 and the
  speed is the same, so this is a draw of the 167 release, not an effect of the prefetch.
- **Verdict:** failed (neutral on the judge, reverted).
- **Lessons:** confirms 070 and 154: the column reads of the insertion are not what slows the judge down. A local
  −2.2% with small errors again did not carry over.
