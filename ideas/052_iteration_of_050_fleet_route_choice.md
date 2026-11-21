# 052 – Fleet minimisation: empty the sparsest route

- **Parent:** 050 (code of `8f09f60`)
- **Date:** 2026-11-22

## Idea

050 empties the route with the fewest customers. Empty the route with the fewest stops per car-day instead
(visits / days run): the weakest car-days, e.g. g22's rural routes that run 40 days with ~5 stops.

## Why

- One route too many costs a car on almost every day; the sparsest route wastes the most fee per stop.

## Expected effect

g22/t24 −0.3 to −0.5%, grouped type unchanged.

## Implementation notes

- Macro `FM_SEL` (0 = fewest customers, 1 = fewest stops per car-day). Screen seeds 621–630 on g22, g20,
  g19, g14, t24, t18, g23 vs 050.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (uncommitted macro, discarded).
- **Results:** 10 seeds, paired vs 050: g14 −2.33 ± 1.41% (t −1.7), g19 −0.53 ± 0.75%, g20 −0.09 ± 0.28%,
  g22 +0.40 ± 0.26% (t +1.5), g23 +0.11 ± 0.09%, t18 +0.02 ± 0.42%, t24 −0.14 ± 0.34% (5 seeds: −0.77, t −2.1);
  pooled −0.37 ± 0.26% (t −1.4).
- **Verdict:** failed (not significant; the 5-seed t24 signal vanished; g22, the target, slightly worse).
- **Lessons:** which route is forced out matters little; the kick itself does the work.
