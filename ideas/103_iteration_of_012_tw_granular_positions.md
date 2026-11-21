# 103 – Granular insertion positions from time-window-aware neighbours

- **Parent:** 012 (granular insertion), motivated by the compute diagnostic below
- **Date:** 2026-11-21

## Idea

In `reinsert`, evaluate only the positions whose day neighbours (the customers sharing a day with c just before and
after the position, or the depot) include one of c's `GRAN` nearest customers. If no candidate route has an allowed
feasible position, or a new route would be opened, the candidate routes are scanned again exactly.

The neighbour score is time-window-aware: j directly after i costs `t(i, j)` + the wait before j's window + the
lateness at j (i served at the start of its window); score = the cheaper order.

## Why

Compute diagnostic (judge-level fixed work, rc099, 4 seeds): 3× the work gives −1.6% (r17), −2.1% (r19),
−1.8% (r22), −1.75% (r16), −1.0% (r20). That is the size of our gap to the leaders (ortru 94.68 vs 93.92), so
throughput is the lever. The position scan in `bestInsertImpl` is ~80% of the time (r17 profile).

## Expected effect

×1.2–2 iterations on the big tests, pooled −0.2% or better.

## Implementation notes

- Class of equivalent positions (no shared day in between): allowed if the sharing predecessor or the next
  sharing successor is marked; the depot ends are always allowed. A forward pointer finds the successor.
- `granMark` stamped per reinsert; `gnbr` built once, O(N²).
- Distance neighbours (the ruin list, 40) are wrong for "many windows" urban types (r20 +1.35% at G40).
- CHECK_PRUNE skips the comparison while granular (not exact by design).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `eec79ee` (reverted in `ca64e4a`). Judge submission `results/judge/eec79ee.txt`, speed probe
  `results/judge/132b4d3.txt`.
- **Results** (fixed-work, judge calibration, change% vs rc099, positive = worse):
  - Distance neighbours: G40 +0.12%, G20 +1.60% (r20 +5.3%, r22 +6.3%); G40 early-phase only +0.01 to +0.03%.
  - Time-window neighbours: G40 −0.21%, G60 −0.27% (seeds 16–25), G60 −0.26% on seeds 26–35 (all 10 tests
    better), G80 −0.16%, G100 −0.23%. Model iterations ×1.13 (t18) to ×1.96 (r22).
  - Old suite: pooled −0.06%, but g19 +1.0 to +1.2% (16 seeds; more routes early). Rechecking before a new
    route and a minimum of routed neighbours did not fix it; the realistic grouped variants x19a–f: −0.06%.
  - Judge, one draw: **92.95** (db8e15b 93.63): t18 0.9711 (0.9938), t15, t20, t21 −0.03 to −0.045 G/X; t22 +0.034.
  - Judge speed probe (8000 iterations): tests 6–25 22.02 s vs 23.06 s (30adb93), only ×1.05. Per test:
    t22 ×1.25, t17/t20/t21 ×1.12–1.14, t24 ×1.07, t18 ×1.02, t16/t14 ×1.06. The fixed-work model predicted
    ×1.2–1.9.
  - Re-screen with the work rate of each test scaled to the judge-measured speedup: pooled −0.04% (neutral;
    r16 −0.59, r22 −0.39, r17 +0.47).
- **Verdict:** failed (neutral at the true judge speed).
- **Lessons:**
  - The fixed-work model overstates speedups that come from skipping (position, day) evaluations; on the
    judge a skipped position saves far less than the model's W_POS/W_FAST weights say. Speed ideas of this
    kind need a judge probe before the quality screen, and the screen should use the measured speedup.
  - Distance-only neighbours miss the right positions on many-window instances; a time-window-aware score
    fixes that.
