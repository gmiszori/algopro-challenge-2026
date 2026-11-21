# 114 – One extra candidate route from farther neighbours

- **Parent:** 007 (and 034)
- **Date:** 2026-11-21

## Idea

`reinsert` takes its candidate routes from the routes of the customer's 40 nearest neighbours. Add `EXTRA_R`
(1) more route: the route of a random neighbour of rank 40–`NBR_C` (100), if it is not a candidate already.

## Why

In the real tests the rural customers sit in villages (t24: median nearest-neighbour distance 0.33 km,
clusters of up to 28). The 40 nearest neighbours are then mostly in the same village and the same 1–3 routes.
Measured (FIXED_ITERS 3000): mean candidate routes per reinsertion and the share with ≤ 3 routes:

| Test | Mean candidate routes | ≤ 3 routes |
|---|---:|---:|
| t18 | 2.61 | 86% |
| t24 | 3.39 | 58% |
| t06 | 3.45 | 54% |
| v192 | 2.68 | 70% |
| r17 | 4.56 | 20% |

The `CAND_ROUTES` = 20 limit never binds. Because a village customer can only move between the routes
already serving its village, the structure stays locked. The realistic suite (no villages) hid this.

## Expected effect

Better results on the real tests (t24, t06), neutral on the suite.

## Implementation notes

A second neighbour list `nbrC` (the 100 nearest; the first 40 are `nbr`). Two random draws for up to one new
route. `EXTRA_R` 0 is decision-identical to the previous release.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cc61550` (log row 114).
- **Results:** fixed-work, seeds 16–25 (negative = better):

  | Setting | Real tests t06/t12/t18/t24 | Realistic suite | Grouped set |
  |---|---:|---:|---:|
  | All 100 nearest as candidates (no random pick) | | | v191 −1.9%, others worse, ×0.6–0.87 iterations |
  | 1 extra of 40–150 | −0.39% (t −3.2), t24 −1.21% | ±0.00% | −0.16% |
  | 1 extra of 40–100 (chosen) | −0.38% (t −2.8) | −0.15% (t −1.2) | |

  - For the chosen setting, per test on the real tests: t24 −1.50% (t −3.8), t06 −0.14% (t −3.3), t12 +0.02%,
    t18 +0.08%. Iterations ×0.93–1.0.
  - Judge: **93.88** (`results/judge/cc61550.txt`); release db8e15b scored 93.63.
  - Per test above our historical means: 17 3.84, 19 3.55, 21 3.66, 22 3.25, 23 3.85 (new max), 24 3.88.
- **Verdict:** worked.
- **Lessons:**
  - Check the instance structure of the real tests before tuning on generated ones.
  - Neighbour-based candidate lists collapse when customers cluster tightly; a little random diversity is
    cheap and effective.
