# 085 – Detour tournament for the cost-weighted ruin seeds

- **Parent:** 058
- **Date:** 2026-11-21

## Idea

When 058 picks a seed from a cost-weighted route, draw `SEED_TOUR` random customers of that route and take the
one with the largest detour d(prev, c) + d(c, next) − d(prev, next), weighted by its number of active days.
`SEED_TOUR` 1 is the current uniform choice.

## Why

A light version of worst removal (024 failed on its cost per iteration): misplaced customers with a large detour
get ruined more often, at almost no cost (a few distance lookups per ruin).

## Expected effect

−0.1 to −0.3% pooled, mostly on scattered and rural types.

## Implementation notes

Only `seedCustomer` changes; the detour uses the full route order (not per day).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (screen binaries only; code in the scratchpad).
- **Results:** judge level, against the release candidate, change% > 0 is worse.
  - Seeds 16–25: `SEED_TOUR` 2 / 3 / 5 pooled −0.10 / 0.00 / −0.08%; g23 −1.17 / −0.79 / −0.88% (t −3.0 / −2.5 /
    −2.2), g14 +0.3 to +0.4%, t24 +0.2 to +0.35%.
  - Seeds 26–35: 2 / 5 pooled about 0 / +0.1%; g23 −0.19 / −0.51%, t18 +0.39 / +0.56%.
  - 20 seeds pooled: 2 −0.03% (t −0.4), 5 +0.05%.
- **Verdict:** failed (neutral).
- **Lessons:** biasing ruins towards large detours helps the rare-visit rural type a little and hurts the
  others as much. Seed choice is not a lever any more (with 058 and 072).
