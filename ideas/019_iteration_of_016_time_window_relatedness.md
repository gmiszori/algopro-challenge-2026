# 019 – Time-window relatedness (Shaw-type ruin)

- **Parent:** 016 (independent of 018; combine later if both work)
- **Date:** 2026-11-20

## Idea

A third neighbour list `nbrTW[i]`: the NBR = 40 customers j with the smallest
`d(i,j) + d(j,i) + λ · (|a_i − a_j| + |b_i − b_j|)`, where λ converts seconds to metres. With probability
`TWREL_P` a related ruin takes the seed's `nbrTW` instead of `nbr`. λ = `TW_LAMBDA` × the instance's typical
speed (metres per second), the speed being the median of `d(0,i) / t(0,i)` over the customers.

## Why

- On many-windows instances (judge 1, 9, 20, 22; generated g20/g22, idea 017) 26–41% of the car-days are
  duration-bound with 4.5–4.8 h mean waiting. The departure time τ of a route is the same every day, so a
  route that mixes early and late windows waits on the days when only its late customers are active. Good
  solutions group customers by time of day as well as by place (morning routes, afternoon routes).
- The related ruin is purely geographic: it never removes "the late customers of this area" together, so the
  search has no move that re-sorts a region's customers into time-coherent routes. This is the Shaw removal
  of Ropke & Pisinger (relatedness = distance + time-window difference), which our ruin lacks.
- On the local tests ~90% of the customers share two windows, so `nbrTW` ≈ `nbr` there except for the few
  special windows: little risk on local types.

## Expected effect

Screening: g22 and g20 −1% or better at `SLOW=4` and `SLOW=1`; local tests neutral (±0.5%).

## Implementation notes

- `buildNeighbors()`: also build `nbrTW` (same `partial_sort` over all j ≠ i with key
  `(long long)(d(i,j) + d(j,i)) + llround(λ · (|A[i] − A[j]| + |B[i] − B[j]|))`, ties by j). λ computed once:
  median over i of `D(0,i) / max(1, TT(0,i))` (m/s), times `TW_LAMBDA`.
- Macros: `TWREL_P` (default 0.0) and `TW_LAMBDA` (default 1.0). In `ruin()`, related branch: the list is
  `nbrTW[s]` if `TWREL_P > 0 && urand() < TWREL_P`, else `nbr[s]` (the `TWREL_P > 0` guard keeps the random
  stream unchanged at 0; draw right after choosing the seed). If 018 is already in the code, draw the 019 choice
  after the 018 choice and let 019 win only when 018 did not pick `nbrDay`.
- Default must be decision-identical (the `FIXED_ITERS=3000` `cmp` check of 016, 15 runs).
- Screening: (TWREL_P, TW_LAMBDA) = (0, –) base, (0.5, 0.3), (0.5, 1), (1, 0.3) (λ = 1: a window 1 h later
  at both ends counts like ~80 km in town, already strong); tests t06, t12, t18, t24,
  gen/g20_urban_many.in, gen/g22_urban_many.in; seeds 76–80 (seeds 61–75 are reserved for 018); `SLOW=4` and
  `SLOW=1`; `python3 tools/score.py`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
