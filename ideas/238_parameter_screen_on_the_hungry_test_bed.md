# 238 – Parameter screen on the hungry test bed

- **Parent:** 237 (test bed), 235 (motivation)
- **Date:** 2026-11-26

## Idea

Screen the main search parameters again, but on instances that behave like test 22: the test bed `gen237/nestedH_1`, `nestedH_2`
and the real t24 (judge slope +2.5%, 235). One macro per variant, both directions:

| Variant | Macro | Release | Variant value |
|---|---|--:|--:|
| `rm40`, `rm140` | `RUIN_MAX` | 85 | 40, 140 |
| `tf9`, `tf36` | `TEMP_FACTOR` | 18 | 9, 36 |
| `cr10`, `cr40` | `CAND_ROUTES` | 20 | 10, 40 |
| `rel40` | `R_REL` / `R_STR` | 0.20 / 0.75 | 0.40 / 0.80 (more related, fewer strings) |
| `str95` | `R_STR` | 0.75 | 0.95 (fewer whole-route ruins) |
| `sr3` | `STR_ROUTES` | 2 | 3 |
| `rr80` | `ROUTE_REMOVE_MAX` | 40 | 80 |
| `stall0` | `STALL_F` | 0.2 | 2.0 (no reset to the best) |

## Why

235–237: test 22 is compute-starved (+3.4% at a quarter of the search against +1.3% for our analogs), and the cost per iteration on
the test bed is normal (profile: insertion 84%, as on t24 and k22a; 24k iterations per judge run against 29k on k22a): the search
needs more iterations to converge there. Every parameter screen so far (181, 182, 189–191, 194, 201, 202, 225) ran on suites with
slopes of 1.1–1.5%, so their plateau need not hold in this regime.

## Expected effect

One or two variants better by 0.5–1% on the test bed. Rule, fixed in advance. Stage 1: nestedH_1, nestedH_2, t24, seeds 2381–2383
(9 pairs per variant, fixed work at judge level, calibration `k22a` for the test bed). A variant goes on if its mean is at most −0.5%
with t ≤ −1.5. Stage 2 (at most the two best): fresh test-bed instances (`nestedH` generator seeds 32373, 32374) and t24, seeds
2384–2387 (12 pairs), plus gen12 (20 instances, seeds 2384, 2385, 40 pairs) as the guard for the other types. Adopt (for all instances
or behind a gate) if the hungry pairs are at most −0.5% with t ≤ −2.0 and gen12 is not worse than +0.1% with t ≥ 1.5; a gate is only
allowed if gen12 is worse, and then by an instance feature fixed before stage 2 (visits per day / N).

## Implementation notes

Macros only, `-D` on the non-EVAL build (`build/x238/<variant>`); base = `build/x235/base`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (macros with `-D`, binaries `build/x238/*`); stage-2 instances `gen237/nestedH_3`, `nestedH_4`. Gate fixed before
  stage 2 (not needed): visits per day / N ≥ 0.33.
- **Results:** fixed work at judge level, no invalid output.

  Stage 1 (nestedH_1, nestedH_2, t24; seeds 2381–2383; 9 pairs each):

  | Variant | Mean | se | t |
  |---|--:|--:|--:|
  | **`rm40`** | **−1.127%** | 0.590 | **−1.91** |
  | `rr80` | −0.301% | 0.430 | −0.70 |
  | `tf9`, `sr3`, `rel40` | +0.03 / +0.06 / +0.18% | 0.41–0.58 | |
  | `cr10`, `str95`, `tf36`, `rm140` | +0.31 / +0.32 / +0.38 / +0.45% | 0.32–0.61 | |
  | `cr40`, `stall0` | 0 (decision-identical: the cap of 20 does not bind, no stall reset on these) | | |

  `rm40` per instance: nestedH_1 +0.28 / +0.38 / +0.44%, nestedH_2 −4.25 / −3.09 / −0.05%, t24 −1.51 / −2.47 / +0.13%.

  Stage 2, `rm40` only: hungry (nestedH_3, nestedH_4, t24; seeds 2384–2387; 12 pairs) **−0.676%, se 0.456, t −1.48** (nestedH_4
  −1.83%, nestedH_3 −0.34%, t24 +0.14%); guard gen12 (seeds 2384, 2385; 40 pairs) +0.267%, se 0.238, t +1.12 (type 24 analog +1.36%,
  t +2.7; 19 +1.9%, 23 +1.3%; 25 −1.3%, 21 −0.5%).
- **Verdict:** failed: stage 2 misses the t (−1.48 against −2.0). Nothing adopted.
- **Lessons:** smaller ruins help some hungry instances a lot (nestedH_2, nestedH_4: −1.8 to −4%) and others not at all; the effect
  is instance-specific, not a property of the regime. The other parameters are flat in the hungry regime too, so a parameter is not
  what the rivals have on test 22.
