# 132 – Real urban radius in the generator; stall reset

- **Parent:** 105 (reset to best), 089 (realistic instance model)
- **Date:** 2026-11-22

## Idea

1. Generator: in the real Budapest tests (t06, t12, t18) the urban customers (Budapest + Pest county) reach
   77 km euclidean from the depot (deciles 0/4/6/8/10/13/17/22/29/38/77 km). The generator drew them from a
   normal with sd 8 km, capped at 25 km. New option `--urban-r real`: a log-normal radius (median 13 km,
   σ 0.84, cap 85 km). Instances in `gen7/` (types 16, 17, 20, 21, 22) and calibration file
   `tools/fw_calib_urban7.txt`.
2. Stall reset: if no new best was found for `STALL_F` 0.2 of the search and the current cost is more than
   `STALL_GAP` 1% above the best, continue from the best.

## Why

- Our judge draws on the urban tests spread widely (test 17: G/X 0.961–0.992), but r17 seeds hardly vary
  (sd 0.32%). On gen7 u17a the seed spread is sd 1.19%, and one run (seed 17) found its best at 30% of the
  search. Its current solution then stayed 2.6–5% above that best until the end: 70% of the time was wasted.
- The difference between the best and the worst u17a runs is the route count (19 vs 22 routes, fees 37.6M vs
  43.4M).

## Expected effect

Rare rescues; no cost elsewhere (it fires only after a long stall).

## Implementation notes

`STALL_F` 0 = off. Not during a fleet-minimisation trial.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the log entry of run 132.
- **Results:**
  - u17a seed 17: reset at 0.55, 79.06M → 77.78M.
  - gen7 seeds 16–23: last best at ≥ 0.90 in 47 of 48 runs, so the stall is rare.
  - Fleet-minimisation knobs on gen7 (`FM_CHAIN_END` 0.7, `FM_TRIAL` 2.5, `FM_AT` 0.3): pooled −0.01 /
    +0.02 / +0.08%, flat.
  - Fixed-work against `76a762d`, fresh seeds 24–39 (16 seeds), 0.2 / 1% (negative = better):

    | Set | Change | t |
    |---|---:|---:|
    | Realistic suite | −0.03% | −1.8 |
    | Grouped (21) | −0.05% | −1.9 |
    | Village | −0.11% | −2.9 |
    | gen7 | +0.03% | +1.2 |

  - The variant 0.15 / 0.5%: −0.06 / −0.08 / −0.08 / 0.00%, with w19 +0.16%.
  - Seeds 16–23: grouped −0.12% (t −3.0).
- **Verdict:** worked (small, consistent: a safety net).
- **Lessons:** the real urban radius matters. Urban instances with Pest-county distances have much more
  run-to-run spread; the route count is the deciding structure there.
