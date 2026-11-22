# 133 – Larger ruin (RUIN_MAX 55)

- **Parent:** 007 (ruin size 1 .. min(N, RUIN_MAX), RUIN_MAX 40 from a 5-seed test)
- **Date:** 2026-11-22

## Idea

Raise the maximum number of customers one ruin removes from 40 to 55.

## Why

RUIN_MAX 40 was chosen in idea 007 on 5 seeds, long before the search became several times faster (ideas 045,
046, 087, 126, 129, 130). With more iterations per second, larger ruins (which leave basins more easily) can
pay off. A re-sweep of the old knobs on the realistic urban set gen7 (idea 132) showed it as the only knob with
a consistent signal.

## Expected effect

−0.1 .. −0.4% cost on the large instances; most on the multi-route urban ones.

## Implementation notes

Only the default changes.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the log entry of run 133.
- **Stage 1** (gen7, seeds 16–21, 12 knob variants against the source of `e29a8fc` with `STALL_F` 0):

  | Variant | Change |
  |---|---:|
  | RUIN_MAX 55 | −0.20% |
  | TEMP_FACTOR 27 | −0.31% |
  | TEMP_END 3e-4 | −0.31% |
  | RUIN_MAX 30 | +0.31% |
  | CAND_ROUTES 12 / 30, RUIN_CW 0.5, EXTRA_R 2, NBR_C 150, TEMP_FACTOR 12, TEMP_END 3e-3 | within ±0.16% |

- **Stage 2** (seeds 22–33):

  | Variant | gen7 | Suite |
  |---|---:|---:|
  | RUIN_MAX 55 | −0.12% | −0.34% (t −2.3) |
  | TEMP_FACTOR 27 | +0.21% | −0.19% |
  | TEMP_END 3e-4 | +0.02% | −0.02% |
  | Both TEMP changes | +0.10% | −0.04% |

- **Confirmation** against `e29a8fc` (stall reset on), fresh seeds 40–51:

  | Set | RUIN_MAX 55 | RUIN_MAX 70 |
  |---|---:|---:|
  | Suite | −0.44% (t −5.3, worst test t −0.6) | −0.33% (t −3.9) |
  | Grouped (21 tests) | −0.36% (t −2.9) | −0.20% (t −1.8) |
  | Village | −0.27% (t −2.2) | −0.51% (t −4.0) |

  - With 70, the urban-many instances gain more (r22 −1.36%, w22 −1.72%), but t24 is +0.40% and r25 +0.11%.
  - With 55, the only clear loss is w17 (+0.42%; with 70 it is +0.54%).
- **Feature rule check:** 70 only on many-window instances (share of window starts ≠ the most common one
  ≥ 0.9)? Offline on the data above: −0.375% vs −0.337% for 55. Fresh seeds 90–101, 70 vs 55 on r20, r22,
  w20, w22, u20a, u22a: pooled −0.02% (se 0.12). The urban-many advantage was noise: no rule.
- **Judge:** `4927b64` 94.85 (record; test 23 0.9734 is a low draw, locally g23 55 vs 40 −0.21%).
- **Verdict:** worked. 55 for every instance.
- **Lessons:** old knobs tuned at a much lower iteration rate are worth re-sweeping after big speed-ups.
