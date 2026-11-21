# 073 – Time-window-related (Shaw) ruin and more recreate orders

- **Parent:** 072
- **Date:** 2026-11-21

## Idea

(a) A second neighbour list ranked by distance plus time-window difference (|ΔA| + |ΔB| converted to distance
with the mean speed of the depot legs, weight `SHAW_W`); a related ruin uses it with probability `SHAW_P`.
(b) Two more recreate orders besides random and most-days-first: farthest from the depot first and tightest
window first (`REC_RND`, `REC_DAYS`, `REC_FAR`, cumulative).

## Why

The weakest judge tests (20, 22) are urban with many windows (1–3 h wide in a 13 h day); the related ruin only
looks at distance. SISR uses several recreate orders.

## Expected effect

Lower cost on the urban window types.

## Implementation notes

Defaults decision-identical. Screens at judge level vs the 072 build (`sr25`), seeds 16–25.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cbd1c3f`, reverted in `6a37ab8`.
- **Results:** pooled: `SHAW_P` 0.5 +0.13% (t 1.3), 1.0 +0.06%, 0.5 with `SHAW_W` 0.3 −0.11% (t −1.0); orders
  random .3 / days .3 / far .2 / tight .2 −0.10% (t −1.1), random .35 / days .35 / far .3 −0.04%.
- **Verdict:** failed (neutral).
- **Lessons:** neither window relatedness nor new orders move the urban types; distance relatedness and strings
  already capture what matters.
