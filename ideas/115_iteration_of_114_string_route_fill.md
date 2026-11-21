# 115 – String ruin fills its routes from farther neighbours

- **Parent:** 114
- **Date:** 2026-11-21

## Idea

The string ruin cuts strings from up to `STR_ROUTES` (3) routes, found among the 40 nearest neighbours of the
seed customer. When these give fewer than 3 routes, take more routes from neighbours 40–100 (`STR_FILL`).

## Why

Same lock as 114: in a village the nearest neighbours share 1–2 routes. Measured share of string ruins that
touch 1 / 2 / 3 routes: t24 8 / 19 / 73%, t18 10 / 26 / 63%, w19 5 / 44 / 51%, r17 0 / 3 / 97%.

## Expected effect

Better on village instances (t18, t24, w19), neutral elsewhere.

## Implementation notes

After the existing neighbour loop, continue over `nbrC[s]` from rank `NBR`. `STR_FILL` 0 = off.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, village set (w14–w22, t06, t12, t18, t24), seeds 16–23: +0.48% (t +2.3);
  w19 +2.3%, t24 +0.9%, w21 +0.9%. Same screen: 114 variants `EXTRA_R` 2 +0.60%, `NBR_C` 200 +0.67%,
  `NBR` 60 / `NBR_C` 120 +0.66%.
- **Verdict:** failed.
- **Lessons:** strings from far routes are not related enough; 114's settings (1 extra route of 40–100) stay.
