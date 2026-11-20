# 015 – Cache-friendly distance/time matrices

- **Parent:** 014
- **Date:** 2026-11-20

## Idea

Keep every decision identical, but change how `D(i, j)` and `TT(i, j)` are stored:

1. **Interleave** distance and travel time: one array of `struct { int d, t; }` (8 bytes per pair) instead of
   two separate `int` matrices, so that the (very common) use of both values of a pair costs one cache line,
   not two.
2. **Spatial order of the rows and columns:** the matrix is stored in the order of a space-filling curve over
   the coordinates (x, y) of the customers (depot first). Customer ids stay as they are everywhere else; only
   the matrix index goes through a small permutation `pos[i]` (an `int` array of N + 1, always in cache):
   `D(i, j) = mat[pos[i] * (N + 1) + pos[j]].d`. Customers near each other in space are then near each other
   in the matrix, so the rows/columns touched while evaluating one route stay in few cache lines.

## Why

- The judge runs our big tests at ~1/4 of our speed (012). A slower core explains part of that; cache and
  memory contention on a shared judge machine probably explain the rest (a typical server core has 1–2 MB of
  L2; our t24 matrices are 2 × 6.4 MB, accessed randomly). The Apple M5 hides this (16 MB L2 per cluster), but
  4 parallel t24 runs (51 MB of matrices) do not fit there either, so the effect is measurable locally with
  4 concurrent runs.
- Every insertion evaluation reads `TT` 3× and `D` 3× (`fastSlot`), the simulations read both per stop.
- The coordinates are informational for the cost, but they are fine as a locality hint: they are real
  geographic positions (statement), and a wrong hint costs only speed, never correctness.

## Expected effect

- Identical decisions (`FIXED_ITERS` identity).
- Time of `-DFIXED_ITERS` runs on t24 and t18 with **4 concurrent copies** (cache pressure): −15% or more;
  with a single copy: not slower.
- At `SLOW=4` / `SLOW=1`: mean cost not worse; iterations up on t18/t24.

## Implementation notes

1. Read the coordinates (today they are skipped in `readInput`). Compute `pos[]`: depot at 0; customers
   sorted by their Hilbert-curve index on a 2^16 × 2^16 grid of the scaled coordinates (min/max of x and y →
   0..65535; standard iterative `xy2d`). Ties by id. If all coordinates are equal (example test), the order
   is simply by id.
2. One `vector<DT>` with `struct DT { int d, t; }` of size (N + 1)², filled while reading: the input gives
   `d` then `t` as two full matrices, so read `d` into place first, then `t` (row i, column j of the input →
   `mat[pos[i] * (N + 1) + pos[j]]`).
3. `D(i, j)` and `TT(i, j)` become `mat[(size_t)pos[i] * n1 + pos[j]].d / .t` (keep `pos` and `n1` as
   globals; `static inline`). Where both values of the same pair are used together, a helper returning the
   `DT` is fine, but not required.
4. Macro `MATRIX_LAYOUT` (0 = old: two separate matrices in id order, 1 = interleaved in id order, 2 =
   interleaved in spatial order; default after evaluation) so the effect of each step can be measured.
5. Verification: `FIXED_ITERS=3000` identity for layouts 1 and 2 vs 0 (t04, t06, t12, t18, t24, seeds 1–3).
6. Timing (no other load on the machine): `-DFIXED_ITERS=15000` on t24 and `-DFIXED_ITERS=40000` on t18, for
   each layout: (a) one copy alone, (b) 4 copies at the same time (report the mean user time per copy). Two
   repetitions each.
7. Deciding run (layout with the best 4-copy time, if not slower alone): vs layout 0 on t06, t12, t18, t24,
   fresh seeds 26–35, at `SLOW=4` and `SLOW=1`; keep if no test's mean cost is more than 1% worse.
8. If kept: set the default, commit (`perf: cache-friendly distance/time matrices (idea 015)`),
   `tools/run_all.sh 015`, commit results/log.csv, push. Memory: (N + 1)² × 8 bytes = 18 MB at N = 1500, the
   same as today.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `467577c` (macro `MATRIX_LAYOUT`, default 1 = interleaved, ids unchanged), log `4f4c296`.
- **Results:** logged run of `467577c` (search end 9.95 s):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 9.97 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 9.97 |
| t06 | 34,284,382.90 | 0.9800 | 0.941302 | 10.16 |
| t12 | 25,573,814.80 | 0.9541 | 0.868526 | 10.16 |
| t18 | 72,466,903.12 | 0.9701 | 0.912950 | 10.16 |
| t24 | 215,219,436.62 | 0.9757 | 0.928995 | 10.16 |

  (10.16 s = macOS launch overhead under parallel load; the solver stops at 9.95 s.)

  Exactness: layouts 1 and 2, `FIXED_ITERS=3000`, stdout byte-identical to layout 0 (t00–t24, seeds 1–3).

  FIXED_ITERS user time, mean of 2 repetitions (single copy / 4 concurrent copies): t24 layout 0 4.06 / 5.28,
  layout 1 4.01 / 4.93 (−6.6%), layout 2 4.19 / 4.76 (−9.8%); t18 layout 0 3.67 / 4.30, layout 1 3.66 / 4.02
  (−6.5%), layout 2 3.81 / 4.09.

  Deciding run, seeds 26–35, layout 0 / 1 / 2: `SLOW=4` sums 3.505 / 3.506 / 3.485, `SLOW=1` 3.688 / 3.671 /
  3.664; all per-test differences ≤ 0.8% (noise); iterations of layout 1 equal to layout 0, layout 2 +4% on
  t24 but −4–6% on t06/t12/t18.

- **Verdict:** partial. Layout 1 is exact, not slower alone and −6.5% time under cache pressure (4 copies);
  kept as a cheap insurance for a loaded judge machine. Layout 2 (Hilbert order) is slower alone (the `pos[]`
  indirection) and not kept. Target (−15% under pressure) missed.
- **Lessons:**
  - The matrices are not the main memory bottleneck on the M5; the remaining time is the fast path's own
    work. Exact constant-factor tuning is close to exhausted: further gains need fewer evaluations.
