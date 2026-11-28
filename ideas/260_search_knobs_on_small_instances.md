# 260 – Search knobs on small instances

- **Parent:** 256 / 257 (the N 100–236 range), 194 (knobs of the small-N runs), 151 (ruin knobs)
- **Date:** 2026-11-28

## Idea

256 showed that a knob tuned on N ≥ 300 suites can be off on the N 100–236 range (a fifth of the hidden set). Screen the other
search knobs there, on top of 256: start temperature, the ruin mix and the stall reset. Seven variants, each a `-D` build:

| Variant | Setting | Release value |
|---|---|---|
| A | `TEMP_FACTOR` 9 | 18 |
| B | `TEMP_FACTOR` 36 | 18 |
| C | `R_REL` 0.40 (related ruin twice as often, strings 0.40–0.75) | 0.20 |
| D | `R_STR` 0.90 (whole-route ruin 10% instead of 25%) | 0.75 |
| E | `R_STR` 0.55 (whole-route ruin 45%) | 0.75 |
| F | `STR_ROUTES` 3 | 2 |
| G | `STALL_F` 0.1 (earlier reset to the best) | 0.2 |

## Why

The small-N knobs were screened only for all N ≤ 700 together (194) or on N ≥ 300 suites (151, 181); since 256 the runs at N 100–236
do about 1.4× the iterations with smaller moves, so the balance of the schedule and of the ruin mix may have moved. Rivals lead on
test 7 (K-limited, N 100–200).

## Expected effect

One variant −0.1 to −0.2% on the N 100–236 instances, most neutral. Seven variants make a winner's curse likely (246–249), so the
rule is stricter than for a single variant. Rule, fixed in advance:

- **Stage 1:** each variant against 256 (`19058fe`), fixed work at judge level, seeds 8601–8604 on the 43 instances of 259 (19 N 110
  K-limited with `CAL=y07`, y06 / y08–y10, the 20 gen14 instances with `CAL=y06` / `y07`): 172 pairs per variant. A variant goes on
  if it pools to ≤ −0.10% with t ≤ −2.0 and no group (N 110 K-limited, small K = N, gen14 K = N, v07) is worse than +0.1%. At most
  the two best passing variants go on.
- **Stage 2:** the variant as code, only for 100 ≤ N < 236 (all other N unchanged), fresh seeds 8611–8618 on the same 43 instances
  plus y01–y05 and z11a (2 seeds, must keep their cost exactly); adopt if ≤ −0.06% with t ≤ −2.0 and no group worse than +0.1%.
- **Judge:** head to head with 256, at least 20 + 20 alternating (totals only); 256 stays last unless the new mean is at least
  256's in that series.

## Implementation notes

Stage 1 builds `build/x260/{base,A..G}` from `19058fe` with `-D` flags (they change all N, only N < 236 is measured). The stage-2
code would replace the macro by `(N >= 100 && N < 236 ? value : macro)` at its use.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` builds `build/x260/{A..G}` against `build/x260/base` = `19058fe`).
- **Results:** stage 1, fixed work at judge level, seeds 8601–8604, 43 instances, 172 pairs per variant, no invalid output
  (variant − 256, pooled; groups N 110 K-limited / gen14 K = N / small K = N / v07):
  - A `TEMP_FACTOR` 9: +0.018% (se 0.044, t +0.40); +0.11 / −0.04 / −0.18 / +0.00.
  - B `TEMP_FACTOR` 36: −0.012% (se 0.038, t −0.31); −0.09 / +0.09 / −0.02 / −0.04.
  - C `R_REL` 0.40: −0.023% (se 0.037, t −0.61); −0.02 / −0.01 / −0.12 / +0.02.
  - D `R_STR` 0.90: **−0.047%** (se 0.037, t −1.28); −0.02 / −0.04 / −0.18 / −0.06.
  - E `R_STR` 0.55: +0.065% (se 0.042, t +1.57); +0.10 / +0.06 / −0.02 / −0.00.
  - F `STR_ROUTES` 3: −0.041% (se 0.039, t −1.07); −0.09 / +0.05 / −0.12 / −0.07.
  - G `STALL_F` 0.1: −0.008% (se 0.038, t −0.20); +0.05 / −0.03 / −0.15 / −0.04.
- **Verdict:** failed at stage 1: no variant reaches ≤ −0.10% with t ≤ −2.0 (best D −0.047%, t −1.28).
- **Lessons:** on N 100–236 the temperature, the ruin mix and the stall reset are on a plateau too (all within ±0.07%); only the ruin
  size (256) was off there. The small K = N group (y06 / y08–y10, 16 pairs) is lower in every variant (−0.02 to −0.18%): a common
  base-seed effect, not a knob effect.
