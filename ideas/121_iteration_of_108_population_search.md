# 121 – Population search with route-based crossover (HGS style)

- **Parent:** 108
- **Date:** 2026-11-22

## Idea

A genetic-style population on top of our ruin-and-recreate search (Vidal's HGS is the state of the art for
VRPs):

1. `POP_N` individuals each run the hot part of the schedule (0 .. `POP_G1` = 0.3) independently, in a share
   `POP_F1` of the time.
2. Crossover: a child takes a spatially coherent group of one parent's routes (nearest centroids to a random
   route's, 20–60% of the customers) and the other customers in the other parent's route order. A short
   search (`POP_G1` .. `POP_G1` + `POP_G2`) improves it, and it replaces the worst individual if it is better and
   not a duplicate (binary tournament for the parents).
3. The best individual runs the rest of the schedule, with fleet minimisation.

Variant `POP_FLEET`: individuals 1, 3, … start from individual 0 with one route fewer (fleet minimisation)
and keep that fleet size.

## Why

On the grouped type our seeds spread widely, and the best of 12 seeds is 3–6% better than the mean (119). The
basin is set early. A population with crossover is the standard way to combine good structures instead of
relying on one run's luck. On v191 the best solution has 9 routes, typical runs 10.

## Expected effect

A smaller seed spread and a better mean on the grouped type.

## Implementation notes

- `ruinAndRecreate` takes the schedule slice, a fixed start temperature, a fleet-minimisation switch and a
  route cap; the defaults are decision-identical, checked.
- Only with K ≥ N, since a child may have more routes.
- Patch saved outside the repository (scratchpad `idea121.diff`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, seeds 16–23 (negative = better):

  | Variant | Test-19 set | Village set | Realistic suite |
  |---|---:|---:|---:|
  | 2 individuals, `POP_F1` 0.35 | −0.22% (t −1.1) | +0.18% (t 1.7) | +0.21% (t 2.5) |
  | 3 individuals | −0.09% | | |
  | 3, education 0.02 / `POP_G2` 0.05 | −0.17% | +0.40% | +0.23% |
  | 4 individuals, `POP_F1` 0.5 | +0.02% | | |
  | `POP_FLEET` 2 / 3 individuals | +0.18% / −0.03% | | |
  | `POP_FLEET`, cooler slice for the capped one | +0.55% / +0.69% | | |

  - Seed spread on the grouped type shrinks: v191 ±1.4% → ±0.3–0.7%, v192 ±2.1% → ±1.1–1.3% (mean −1.1 to
    −1.9%), x19e ±1.8% → ±0.5–1.4%.
  - Only 5 children fit into 10 s; crossover children are often worse than their parents.
  - The capped 9-route individuals plateau at ~35M against 29.9M with 10 routes.
- **Verdict:** failed.
- **Lessons:**
  - Within 10 s our search makes only ~12–25k ruin-and-recreate iterations on 800–1400 customers (every
    insertion is evaluated over all 30–40 days). That is far too few for a genetic algorithm, which needs
    thousands of generations with a fast local search.
  - Splitting the time costs more elsewhere (+0.2%) than the crossover gains.
