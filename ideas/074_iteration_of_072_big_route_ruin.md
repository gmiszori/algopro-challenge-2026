# 074 – Whole-route ruin for big routes

- **Parent:** 072 (and 007)
- **Date:** 2026-11-21

## Idea

The whole-route ruin (25% of the ruins since 072) removes a route only if it has at most `ROUTE_REMOVE_MAX` (40)
customers, else a single random customer. On the big tests routes have 45–170 customers, so it is almost always
a single-customer move. Variants: `ROUTE_REMOVE_MAX` 70 / 100, or (`BIG_ROUTE_STR`) a string of k customers of the
chosen (cost-weighted) route instead of the single customer.

## Why

A quarter of the iterations on the big tests look wasted.

## Expected effect

Stronger moves on the big tests.

## Implementation notes

`BIG_ROUTE_STR` 0 is decision-identical. Screens at judge level vs `sr25`, seeds 16–25.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cbd1c3f`, reverted in `6a37ab8`.
- **Results:** pooled: `ROUTE_REMOVE_MAX` 70 +0.32% (t 2.0), 100 +0.20% (t 1.8), `BIG_ROUTE_STR` +0.05%.
  Also (same session): `RUIN_CW` 0.6 −0.08%, 0.95 −0.01%; route share .35 (rel .15 / str .50) +0.07%;
  `FM_AT` 0 +0.07%, 0.25 +0.07%, `FM_BUDGET` 1.0 +0.00%.
  Neighbour list size `NBR` (40): 25 +0.42% (t 3.7), 60 +0.16%, 100 +0.18%.
- **Verdict:** failed.
- **Lessons:** the cheap single-customer moves are useful SA steps; big whole-route ruins cost more than they
  give. The 072 mix is a flat optimum for all ruin knobs.
