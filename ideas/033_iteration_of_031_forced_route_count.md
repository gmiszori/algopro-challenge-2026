# 033 – Diagnostic: does the start's route count trap the K-limited tests?

- **Parent:** 031
- **Date:** 2026-11-20

## Idea

Force the split start (021) to exactly k routes (`SPLIT_K=k`, non-EVAL; the forced split wins against the
insertion starts) and compare the final cost of t12 (K = 11) for k = 8, 9, 10, 11 with the default start.

## Why

The R&R opens a new route only if a removed customer is cheaper as a singleton than anywhere else (never with
fees of 44–100k per day), and removes a whole route only if it has ≤ 40 customers (t12 routes have 47–120).
So the route count is practically frozen at the start's: t12 ends with 8 of 11 routes, on every seed, at
25.2M even with 10× compute (025).

## Expected effect

If the count is the trap, some k ≠ default ends clearly (≥ 1%) cheaper.

## Implementation notes

`splitTour`: if `SPLIT_K` is set and `K < N`, take `dp[k][N]` instead of the cheapest count; `splitStarts`
sets `bestCost = 0` afterwards so that no insertion start replaces it. `tools/compare.sh` with wrapper scripts
that set `SPLIT_K`; seeds 1–3, full speed.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `39ca7b3` (diagnostic, non-EVAL), reverted in `50e397a`.
- **Results:** t12, seeds 1–3, full speed, mean final cost (sd): default 25.43M (0.76%), k = 8 25.30M (0.08%),
  9 25.54M (0.45%), 10 25.69M (0.04%), 11 25.44M (0.73%).
- **Verdict:** failed (the hypothesis): the final cost is within −0.5 … +1.0% for every start route count.
- **Lessons:** t12 is not trapped by the route count. Different starts, seeds, counts and 10× compute all end
  at 25.2–25.7M: G = 24.4M is most likely not reachable on t12 (G is "ambitious", the statement says it may not
  exist). Stop spending effort on t12 specifically.
