# 066 – Judge speed probe (fixed iterations, read the time column)

- **Parent:** 030 (and 065)
- **Date:** 2026-11-21

## Idea

Submit a build that runs a fixed amount of work (`FIXED_ITERS` = 8000: 5 construction orders, then 8000 SA
iterations) and exits. The judge's time column then gives the judge's speed per test; the same build is timed
locally. Later probes of the same kind compare code variants (memory layout, compiler pragmas) on the judge's
hardware instead of on the M5.

## Why

065: the judge gives us ~0.4× the local compute (t24). The M5 has very large caches that hold the 8-byte
distance/time matrix of every test (12.8 MB on t24, ~16 MB on test 23); a typical server core has 1–2 MB of L2.
The insertion loop reads the matrix at scattered places (`mat[prev][c]`, `mat[prev][next]`, the propagation
legs), so the judge may be memory-bound where we are not; memory ideas (031: transposed matrix, leg arrays)
showed no gain locally but were never measured on the judge. A probe measures only the environment (as 030),
not the content of the tests.

## Expected effect

Judge / local time ratio per test. If it is much worse on the big tests (N ≥ 800) than on the small ones (N ≤
140), memory is the bottleneck on the judge and memory-layout work pays.

## Implementation notes

Probe commit = current code + `#define FIXED_ITERS 8000`; reverted right after the submission. Local times
(EVAL build, `-O2`, wall clock, idle M5): t04 0.29 s, t06 0.49, t12 0.38, t18 0.56, t24 1.83; g07 0.42, g21
1.07, g22 2.44, g23 0.66, g25 1.06. The scores of the probe are low (8000 iterations); the user makes the final
submission.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `642d08b` (probe), reverted in `b2ad183`. Judge submission 6290711653003503896 (90.40, probe).
- **Results:** judge time vs local time (best of 3, idle M5), same binary logic:

| Test | N | Matrix | Local (s) | Judge (s) | Judge speed |
|---|--:|--:|--:|--:|--:|
| 4 / t04 | 25 | tiny | 0.05 | 0.070 | 0.71× |
| 6 / t06 | 138 | 0.15 MB | 0.49 | 0.844 | 0.58× |
| 12 / t12 | 467 | 1.7 MB | 0.37 | 0.658 | 0.56× |
| 18 / t18 | 911 | 6.6 MB | 0.56 | 1.049 | 0.53× |
| 24 / t24 | 1263 | 12.8 MB | 1.85 | 4.191 | 0.44× |

  Judge times of the other big tests: 13 1.44 s, 16 1.45, 17 1.65, 20 1.29, 21 2.69, 22 2.23, 23 1.57, 25 1.56.
- **Verdict:** worked (as a probe).
- **Lessons:** the judge's relative speed falls with the matrix size (0.71× → 0.44×): the judge is memory-bound
  on the big tests, where the points are. Memory-layout changes (locality of the matrix accesses) can pay on the
  judge even when they are neutral on the M5; they must be measured with probes of this kind.
