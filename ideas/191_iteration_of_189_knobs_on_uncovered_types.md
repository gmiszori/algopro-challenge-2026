# 191 – The knobs on the types our suites lack (13, 15, 24, 11)

- **Parent:** 189 (the remaining knobs after 179), 089 / 185 (suites)
- **Date:** 2026-11-24

## Idea

The organisers lower G on some tests from 2026-11-24 22:00 (probably where the field was at the cap; in our last draw 13, 14, 15, 17, 24). Three of these types (13: rural normal, 15 and 24: rural with
frequent visits) are missing from gen2 / gen7 / gen8; 24 was only represented by the official t24, which is not used for tuning. New suite gen9/ (3 instances each of 13, 15, 24 and 11, same
generator as gen2, `tools/gen_suite9.sh`); the search knobs are measured on it.

## Why

The types at the cap were never worth anything in points before; the knobs may be off there without us seeing it.

## Expected effect

About 0 (plateau on every other type), perhaps −0.1% on one type.

## Implementation notes

Fixed work at judge level; gen9 rates taken from similar instances (g11 for 13 and 11, r14 for 15, t24 for 24), not calibrated per instance. Nothing is fitted to the official tests.
Stage 1: seeds 901–906 (72 runs per variant): TEMP_FACTOR 12 / 26, RUIN_MAX 40 / 80, ROUTE_REMOVE_MAX 60, EXTRA_R 2, SLACK_F 0.5 / 1.5, RUIN_CW 0.6, R_STR 0.85, FM_AT 0.25.
Rule, fixed before the run: at most the 2 best variants with mean ≤ −0.10% and t ≤ −1.5 go to stage 2 (gen9 seeds 911–930, 240 pairs). Adopted if there t ≤ −2 and on gen2 + gen7 + gen8
(seeds 691–700, 230 pairs) the mean is ≤ +0.05%. No per-type switch in the code.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
