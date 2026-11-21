# 102 – Chained fleet minimisation for the grouped type

- **Parent:** 093 (`FM_CHAIN_END`)
- **Date:** 2026-11-21

## Idea

Turn on the 093 chain: after a kept fleet-minimisation trial, try another removal while the search fraction is
below `FM_CHAIN_END` (0.6 or 0.8).

## Why

Test 19 is our biggest loss vs the leaders (mean 3.46 vs 3.71–3.79), and our judge G/X there is bimodal
(0.90–0.975). Grouped instances like test 19 (N 808, Q 34) generated with six other seeds (`gen3/x19a`–`x19f`)
end with spread fleet sizes across seeds. On x19d, 10–12 routes; on x19e, 10–11 routes; fleetMin keeps its
trial on almost every seed, so the second removal is the missing step.

## Expected effect

Fewer routes on the grouped variants (x19d/x19e), neutral elsewhere.

## Implementation notes

Parameter only (`-DFM_CHAIN_END=0.6/0.8`). New calibration file `tools/fw_calib_x19.txt` gives the x19 variants
the r19 work rate.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (parameter screen on rc099 = `db8e15b`).
- **Results:** fixed-work, seeds 1–10 on x19a–f, seeds 16–25 on the realistic suite (positive = worse):
  - x19 variants: 0.6 pooled +0.04% (x19a +0.38, x19e −0.21); 0.8 pooled +0.09%.
  - Realistic suite: 0.6 pooled +0.01% (r16 +0.17, r25 −0.20); 0.8 +0.03%.
- **Verdict:** failed (neutral).
- **Lessons:** as in 051/062, more removals do not fix the spread in fleet size; the route count at the end
  is set early. The R&R ends at cur/best 1.0001–1.0002 with improvements until the last 0.1 s on every test,
  so the search is still converging, not stuck.
