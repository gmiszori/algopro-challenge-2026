# 265 – Can a run choose its ruin limit online? (diagnostic, iteration of 262)

- **Parent:** 262 (`RUIN_MAX` 40 per instance), 134 (ruin-size schedule), 024 (ALNS)
- **Date:** 2026-11-28

## Idea

262 found that `RUIN_MAX` 40 helps some instances (h24b +1.84%) and hurts others (nH_32375 −1.93%), with no static feature that
separates them. A run could measure the signal itself: log every ruin-and-recreate step (ruin size k, work spent, cost change, accepted)
and compare the gain per unit of work of large ruins (k 61–85) with that of small ruins (k 1–20) in the middle of the search (phase
0.4–0.8). If that ratio predicts the 262 effect, an online rule (lower the limit when large ruins are inefficient) is worth building.

This file is a diagnostic only: no solver change. It was written after the measurement ran (the measurement needed no code in `src/`).

## Why

Every static ruin-size knob is on a plateau (084, 134, 262): the mean effect is zero, the per-instance effects are ±2%. An instance-level
choice that gets the sign right on most instances would be worth up to about +1% cost on those types, but only if the choice can be made
from data the run sees.

## Expected effect

The test: Spearman rank correlation between the ratio (large / small gain per work) and the 262 effect of `RUIN_MAX` 40, over the 21
instances of 262. Expected sign positive (large ruins efficient → limit 40 hurts); build an online rule only if Spearman ≥ 0.6.

## Implementation notes

`build/x265/log.cpp`: the current solver with an `RRLOG` file; after `ruin()` it records the work counter, `curCost` and k; after the
recreate one line `phase k work Δcost accepted`. Two seeds per instance at judge-level fixed work (`tools/fw_calib_179.txt`). `an.py`
gives per-size-bucket statistics, `corr.py` the correlation against `s262a.out` (262's runs, 4 seeds per instance, t24 32).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (diagnostic; logging build in `build/x265/`).
- **Results:**
  - Gross accepted gain per work favours small ruins on every instance (ratio 0.028 nestedH_1 to 0.409 k24b), so the raw signal says
    "always smaller", which 262 refutes (the 024 trap: accepted gain is not where the final optimum comes from).
  - Ratio against the `RUIN_MAX` 40 effect: Pearson **0.31**, Spearman **0.22** over 21 instances. Examples: h24b ratio 0.177 / +1.84%
    (40 hurts), nH_32375 0.042 / −1.93% (40 helps), nestedH_4 0.030 / +1.12% (hurts, against the trend), t24 0.139 / −0.26%.
  - The targets are noisy (4 seeds each, se about 0.5–0.8%), so part of the weak correlation is noise, but nothing near the 0.6 bar.
- **Verdict:** failed (no online rule built).
- **Lessons:** the per-step efficiency of large ruins does not tell which ruin limit wins in the end; large ruins pay off by escaping
  basins, which no per-step gain measures. Together with 084, 134 and 262: ruin size is settled; per-instance adaptation of it has no
  usable signal at our budgets.
