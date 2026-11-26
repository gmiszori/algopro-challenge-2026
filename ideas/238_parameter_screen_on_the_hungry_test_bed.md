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

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
