# 089 – Realistic instance model and suite; knob re-screen on it

- **Parent:** 017 (and 065, 072, 084)
- **Date:** 2026-11-21

## Idea

The real tests (t06/t24 frequent, t12/t18 rare) differ from our generator (`gen/`, 017):

| | real frequent (t06, t24) | real rare (t12, t18) | `gen.py` v1 "frequent" |
|---|---|---|---|
| visits | 20–28% daily + round(j·Q/13) random days (j = 1 for ~60%) | one day for 67–77%, else 2..Q/2 | strictly periodic, every 3/6/9/13 days |
| demand | sparse: median 2, stable; daily: median 8, cv ≈ 1 | median 3 | lognormal, median ~9 |
| pickups | 2–6% of visits, 340–480 | 1% | 2%, 50–480 |
| priority w | sparse median 7–11, daily 32–37 | median 6–13 | log-uniform 3..155 (median 22) |

The judge's table has three visit levels: "rarer" (4, 12, 18, 23), "more frequent" (5, 6, 15, 24), and
unqualified for most tests (14, 16, 17, 19, 20, 21, 22, 25, ...). The unqualified ("normal") level is modelled as
12% daily customers.

`tools/gen.py --model real --daily X` implements this model; `tools/gen_suite2.sh` writes `gen2/` (analogs of
judge tests 14, 16, 17, 19, 20, 21, 22, 25). `tools/fw_calib_judge2.txt` holds the judge-level rates, and
`tools/compare.sh ... -2` screens them with t18 and t24.

## Why

All our "frequent" screens ran on an unrealistic visit structure. Knob optima might differ on the real one.

## Expected effect

A better measuring stick; possibly shifted optima (+0.2–0.5 points).

## Implementation notes

Calibration: one timed local run per instance (4 in parallel), rate × 0.4.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `f4c1ca3` (tools kept).
- **Results:** judge level, seeds 16–25, realistic suite; change% > 0 is worse.
  - `TEMP_FACTOR` 10 / 30: +0.27 / +0.05%.
  - Shrinking ruin (`RUIN_MAX_END` 20): +0.29%.
  - `RUIN_CW` 0.5: +0.16%.
  - `SLACK_F` 0.5: +0.15%.
  - `FM_AT` 0.3: −0.07% (t −1.2).
  - More related ruins (`R_REL` 0.35): +0.31%.
  - Diagnostics on r19:
    - 5× compute gives only −0.8%, with 11–12 routes;
    - capacity 1200 or M 52000 does not lower the cost (the morning windows bind);
    - no route-day pays the rural tariff where the urban one would be cheaper.
- **Verdict:** worked as a tool; the re-screen failed (every knob at its optimum on realistic instances too).
- **Lessons:**
  - The knobs are robust to the instance model.
  - Fees are 45–81% of the cost on the realistic types, and every route with a daily customer runs every day.
