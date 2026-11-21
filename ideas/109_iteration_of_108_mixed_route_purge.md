# 109 – Purge the rural minority of a mixed route

- **Parent:** 108
- **Date:** 2026-11-21

## Idea

A share `R_PURGE` (per mille) of the ruins removes all rural customers of a random mixed route whose rural
customers are a minority (≤ `PURGE_MAX` 60). The reinsertion skips that route (tabu), so it can fall back to
the urban tariff.

## Why

The bad basins on the village instances have a mixed route with many rural customers that pays the rural fee
every day:

| Solution | Mixed route | Total |
|---|---|---:|
| v192 seed 5 | 29 rural + 65 urban | 36.09M |
| v193 seed 3 | 41 rural + 51 urban | 28.38M |
| good v193 | 2 rural, rural-only routes up to 127 customers | 27.83M |

## Expected effect

Escape from those basins.

## Implementation notes

`tabuRoute` checked in `reinsert`'s scan, reset in `fleetMin`. `R_PURGE` = 0 is decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:**
  - Fixed-work, five grouped instances, seeds 1–8: `R_PURGE` 10 +0.47%, 30 +0.41%, 100 +0.40% pooled.
  - Warm start from the bad v193 solution: 28.38M with or without the purge.
- **Verdict:** failed.
- **Lessons:** the rural routes around the purged customers are full, so the reinsertion is much more expensive
  and SA rejects it. The good structure needs several routes rebuilt at once.
