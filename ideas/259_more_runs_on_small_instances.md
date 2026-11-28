# 259 – More runs on small instances

- **Parent:** 193 / 194 / 206 (`RESTARTS` for N ≤ 700), 256 / 257 (the N 100–236 range)
- **Date:** 2026-11-28

## Idea

For 100 ≤ N < 236 run six searches of a sixth of the time (best kept, then the partition) instead of three.

## Why

`RESTARTS` 3 was chosen on N 300–700 suites (193, 194: R 2–6; 206: R 6 with partition −0.081%, t −2.0, a near miss there);
N 100–236 was never measured on its own. Since 256 a run there does about 1.4× the iterations of a release run (y7q1 27k against
19k), and 258 showed that the three runs of a seed often end in the same basin: more, shorter runs may find more basins.

## Expected effect

−0.05 to −0.2% on the N 100–236 instances. Rule, fixed in advance:

- **Stage 1:** `-DRESTARTS=6` against 256 (`19058fe`), fixed work at judge level, seeds 8501–8504 on the 19 N 110 K-limited
  instances (`CAL=y07`), y06 / y08–y10 and the 20 gen14 instances (`CAL=y06` / `y07`): 43 instances, 172 pairs. Goes on if they
  pool to ≤ −0.08% with t ≤ −1.5 and no group (N 110 K-limited, small K = N, gen14 K = N, v07) is worse than +0.1%.
- **Stage 2:** the rule as code (six runs for 100 ≤ N < 236, three for 236 ≤ N ≤ 700 unchanged), fresh seeds 8511–8518 on the
  same 43 instances plus y01–y05 and z11a (2 seeds, must keep their cost); adopt if ≤ −0.06% with t ≤ −2.0 and no group worse
  than +0.1%.
- **Judge:** head to head with 256, at least 20 + 20 alternating (totals only); 256 stays last unless the new mean is at least
  256's in that series.

## Implementation notes

In `solve()`: `R = (N >= 100 && N < 236) ? 6 : (N <= RESTART_N ? RESTARTS : ...)`. The partition and its time `SP_T` stay as
they are. Stage 1 sets `RESTARTS` 6 for all N ≤ 700 but measures only N < 236.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` build `build/x259/r6`).
- **Results:** stage 1, fixed work at judge level, seeds 8501–8504, 43 instances, 172 pairs, no invalid output: `RESTARTS` 6 − 256
  **+0.038%** (se 0.034, t +1.12). N 110 K-limited +0.085% (t +1.34; y7r3 +0.66, y7k_1.0_real +0.44, y7r2 −0.36), gen14 K = N
  +0.025%, small K = N −0.017%, v07 −0.080%.
- **Verdict:** failed at stage 1 (pooled +0.038% against ≤ −0.08% with t ≤ −1.5).
- **Lessons:** shorter runs lose more than the extra basins give, also at N 110: three runs stay right for all N ≤ 700.
