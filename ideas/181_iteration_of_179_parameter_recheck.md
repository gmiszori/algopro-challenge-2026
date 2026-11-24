# 181 – Parameter re-check after the cheaper insertion calls

- **Parent:** 179 (bound of the whole call), 151 (knob re-check), 133 (ruin size), 007 (candidate routes)
- **Date:** 2026-11-24

## Idea

Re-measure the knobs whose cost or benefit the speed-up of 179 may have moved. Structural argument: an excluded (customer, route)
call now costs a fraction of a scan, so offering more candidate routes is cheaper than when `CAND_ROUTES` (007) and `EXTRA_R` (114) were
set; more iterations (about ×1.29 on the judge) may also shift the ruin size and the start temperature.

| Variant | Change (current) |
|---|---|
| `cr14`, `cr28`, `cr40` | `CAND_ROUTES` 14 / 28 / 40 (20) |
| `ex2`, `ex3` | `EXTRA_R` 2 / 3 (1) |
| `rm45`, `rm70`, `rm85` | `RUIN_MAX` 45 / 70 / 85 (55) |
| `tf14`, `tf24` | `TEMP_FACTOR` 14 / 24 (18) |
| `cr28ex2` | `CAND_ROUTES` 28 and `EXTRA_R` 2 |

## Why

133 gained −0.44% after several speed-ups (the ruin size had been chosen on a slower code). 142 and 151 found nothing, at the older speed.

## Expected effect

−0.05 to −0.15% pooled, about 35% chance of a gain of at least 0.1%.

## Implementation notes

Compile-time flags only. Fixed-work runs at judge level with the rates of `tools/fw_calib_179.txt` = the old rates × 1.29: the old
calibration gives the new code the same iterations as the old code (its virtual clock does not see the speed-up). Check: t24 needs
1.75 s for 8000 iterations on the judge (probe `a4d24fc`), i.e. about 44.6k iterations in 9.75 s, the new rates give 34.4k × 1.29 = 44.4k.

Instances: gen2 (8) and gen7 (6), never the local official tests in stage 1. Stage 1: 4 seeds (101–104), paired by seed and instance;
a variant goes to stage 2 if the pooled change has t ≤ −1.5 (at most 3 variants). Stage 2: 10 fresh seeds (201–210) on the same
instances plus t18 and t24 as guards; adopt only if pooled t ≤ −2 and no instance is worse with t ≥ 2.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (flags on `4a079ad`, the code of `a129eb2`).
- **Stage 1** (14 instances × 4 seeds = 56 runs per variant, all feasible; change against base, paired):

  | Variant | Pooled | se | t | Iterations |
  |---|---:|---:|---:|---:|
  | `rm85` | −0.107% | 0.116 | −0.93 | ×0.76 |
  | `tf24` | −0.075% | 0.118 | −0.63 | ×1.00 |
  | `ex2` | +0.009% | 0.121 | +0.07 | ×0.98 |
  | `rm70` | +0.016% | 0.114 | +0.14 | |
  | `tf14` | +0.030% | 0.103 | +0.29 | |
  | `ex3` | +0.082% | 0.114 | +0.72 | ×0.96 |
  | `rm45` | +0.115% | 0.131 | +0.88 | |
  | `cr14`, `cr28`, `cr40` | 0 | – | – | identical to base in 56 of 56 runs |
  | `cr28ex2` | = `ex2` | | | identical to `ex2` in 56 of 56 runs |

  So 12 builds were only 7 distinct variants plus the base. No variant reached t ≤ −1.5: no stage 2.
- **Verdict:** failed: nothing adopted, the parameters stay.
- **Limits of this test:**
  - Low power: se about 0.115%, so a true gain of 0.1% passes the t ≤ −1.5 rule only about a quarter of the time. The result excludes
    large gains (0.3% and more), not the expected 0.05–0.15%. `rm85` is the best of 7 and is not confirmed.
  - The work clock charges a bound slot as `W_POS` and every call `W_CALL`, i.e. the price before 179. This works against `ex2` / `ex3`, the variants of
    the structural argument; their iteration loss (2% and 4%) bounds the bias at about 0.03%, less than the se.
  - The factor 1.29 is one value for all instances (judge range 0.65–0.96 of the old time per test).
- **Lessons:** `CAND_ROUTES` never binds on these instances: the 40 neighbours never gave more than 14 candidate routes; the number of candidate routes is set by
  `NBR` and `EXTRA_R`.
