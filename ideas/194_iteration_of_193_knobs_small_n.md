# 194 – The knobs of the small-N runs after 193

- **Parent:** 193 (three runs for N ≤ 700)
- **Date:** 2026-11-24

## Idea

With a third of the time per run, the optimum of the number of runs, the temperature, the ruin size and the fleet trial may differ for N ≤ 700.

## Why

Until 193 the knobs were measured with one long run; 133 and 182 show a plateau only there.

## Expected effect

Unknown; −0.05 to −0.2% on the tests with N ≤ 700.

## Implementation notes

On top of 193, knobs applied globally in the builds but measured only on N ≤ 700 instances: RESTARTS 2 / 4 / 5 / 6, TEMP_FACTOR 12 / 26, RUIN_MAX 40 / 75, FM_AT 0.3 / 0.5.
Development set: q12a–c, s11a–c, s13a–c, s15a–c, r14 (13 instances), seeds 1801–1810 (130 pairs each). Rule, fixed before the run: at most 2 variants with mean ≤ −0.10% and t ≤ −2 go on; confirmation on new instances (generator
seeds different from gen8–gen10, 16 of types 11–15) and new run seeds with t ≤ −2 and no type worse with t ≥ 2. A type-dependent knob would be applied only for N ≤ 700.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
