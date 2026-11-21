# 107 – New-route ruin

- **Parent:** 093
- **Date:** 2026-11-21

## Idea

A share `R_NEW` (per mille) of the ruins is a related ruin (cost-weighted seed and its neighbours) whose seed
then opens a new route; the other removed customers are reinserted nearest first, so that they can fill it.
SA acceptance decides.

## Why

Village instances (generator option `--villages`, see 108) are bimodal: v192 seeds end 33.2–36.1M with the same
fleet. Getting from the bad structure to the good one needs a new route for a village group, and a single
insertion never pays a 34-day fee.

## Expected effect

Fewer bad outcomes on v191–v193 and x19b/x19e.

## Implementation notes

`newSeed` set in `ruin`, consumed in the recreate; `R_NEW` = 0 is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, v191–v193, seeds 1–8: `R_NEW` 20 −0.04%, 50 +0.47%, 100 +1.53% (t +3.3),
  50 with ruin size ≥ 15 +0.85%.
- **Verdict:** failed.
- **Lessons:** the forced routes stay: runs end with 11 routes instead of 10.
