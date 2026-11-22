# 140 – Shape of the threshold schedule

- **Parent:** 139 (threshold accepting)
- **Date:** 2026-11-22

## Idea

Replace the geometric temperature decay by `T = T_end + (T0 − T_end)·(1 − frac)^p`, which keeps higher
thresholds through the middle of the search (where 134's diagnostic shows the final quality is decided).

## Why

Under threshold accepting the schedule is the only remaining lever on how far above the current cost the walk
stays. `TEMP_END` alone (1e-2 / 3e-3 / 3e-4 under 139) is flat or worse (+0.48 / +0.14 / +0.02% suite).

## Expected effect

−0.1 to −0.3%.

## Implementation notes

`TSCHED` 0 = geometric (default), p > 0 = the power schedule.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 140 (evaluated, reverted next).
- **`TEMP_END` under 139** (seeds 60–67):

  | `TEMP_END` | Suite | gen7 |
  |---|---:|---:|
  | 1e-2 | +0.48% (t +5.3) | +0.42% |
  | 3e-3 | +0.14% | −0.09% |
  | 3e-4 | +0.02% | −0.08% |

- **Stage 1** (seeds 60–67):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | p 1 | +1.37% | +1.29% |
  | p 2 | +0.26% | +0.10% |
  | p 4 | −0.09% | −0.14% |
  | p 3, `TEMP_FACTOR` 9 | +0.04% | −0.48% (t −3.6, all 6 better) |

- **Stage 2** (seeds 70–81):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | p 3, `TEMP_FACTOR` 9 | +0.01% | +0.02% |
  | p 3, `TEMP_FACTOR` 12 | −0.04% | +0.03% |
  | p 4, `TEMP_FACTOR` 9 | −0.03% | +0.13% |
  | p 4, `TEMP_FACTOR` 12 | −0.04% | −0.01% |
  | p 5 | +0.12% | +0.27% |

- **Verdict:** failed (the gen7 stage-1 signal, t −3.6 with all 6 instances better, was noise).
- **Lessons:** the geometric schedule with `TEMP_END` 1e-3 is at its optimum under threshold accepting too.
  Even "every instance better, t −3.6" on 8 seeds can be a false positive: stage 2 is mandatory.
