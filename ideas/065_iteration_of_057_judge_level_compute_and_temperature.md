# 065 – Screens at judge-level compute; hotter start temperature

- **Parent:** 057 (and 006)
- **Date:** 2026-11-21

## Idea

1. Calibrate how much compute the judge gives us compared with the local fixed-work mode, and screen at that
   level (`tools/fw_calib_judge.txt` = rates × 0.4).
2. Re-tune the start temperature there: `TEMP_FACTOR` 6 → 18.

## Why

The judge's t24 costs of our last 8 submissions average 216.6M; local fixed-work runs of the same code (seeds
31–38) average 212.8M at 1×, 215.4M at 0.5× and 217.2M at 0.33× the compute: the judge gives us ~0.4× (it has
always been worse than local on t24; t18 is compute-insensitive, 71.4–71.6M at all levels, and cannot calibrate).
Every earlier knob was tuned at 2.5× the judge's compute. Our results vary a lot between runs, and the
variation is fixed in the hot phase (064), so the temperature is the first knob to check.

## Expected effect

A different temperature optimum at judge level; fewer bad-basin runs (smaller worst-seed column).

## Implementation notes

No code change for the calibration (a second calibration file; its hash keys a separate cache). The start
temperature is `TEMP_FACTOR · cost / N` with the cost of the construction; `TEMP_END` stays relative.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `TEMP_FACTOR` 18 in the commit after `217fec4` (see `results/log.csv`).
- **Results:** fixed-work, paired vs `TEMP_FACTOR` 6, pooled over the 11 screen tests:
  - judge level, seeds 11–15: 4 +0.12%, 9 −0.53% (t −2.1); old base `8f09f60` +0.65% (today's changes hold);
    `RUIN_MAX` 25 +0.71%.
  - judge level, fresh seeds 16–25: 9 −0.40% (t −1.8), 12 −0.57% (t −2.6), **18 −0.82% (t −5.0), every test
    better (worst t −0.6)**, worst seeds much better (g14 worst +0.99% vs +8–11%).
  - judge level, vs 18: 27 −0.03%, 40 −0.16% (t −1.4), 18 with the old absolute end temperature +0.07%.
  - full local compute, seeds 16–25: 18 −0.50% (t −3.6), 27 −0.47% (t −4.1), 40 −0.45% (t −3.5); the only
    worse test is g07 (+0.20%, t 1.9; neutral at judge level).
- **Verdict:** worked (`TEMP_FACTOR` 18).
- **Lessons:** screen at the judge's compute level: the judge's machine gives ~0.4× of the M5. Idea 006 tuned
  the temperature at much less code speed and 043 found it flat at full compute; at judge level a hotter start
  explores the grouping more before the basin is fixed. Other knobs tuned at full compute (ruin size, fleet
  timing, construction time) are candidates for a re-check at judge level.
