# 226 – Guided local search: arc penalties in the insertion key

- **Parent:** none (new escape mechanism; related to 055 / 219, the insertion key)
- **Date:** 2026-11-26

## Idea

Guided local search (Voudouris & Tsang; KGLS for large CVRP) on top of the ruin and recreate:

- every `GLS_EVERY` 16 iterations, the arc a → b between two customers of a day sequence of the current solution
  with the largest d(a, b) / (1 + penalty(a, b)) gets one more penalty (depot arcs never);
- while the penalties are on (until `GLS_TO` 0.9 of each run), the insertion key of c at a slot adds
  λ · (penalty(prev, c) + penalty(c, next)) on each of c's days, with λ = `GLS_A` · current cost / (number of
  day arcs of the solution);
- the next ruin seed is an end of the newly penalized arc (`GLS_SEED` 1);
- acceptance, the best solution and the reported cost stay exact. The penalties start empty in every run.

## Why

The urban many-window type (20, 22) and the grouped type (19) lose the most points, and 10× or 100× compute
does not help there (144, 159): the search is stuck in a basin, not short of time. Every escape tried so far
changed the ruin side (188, 162, 173) or restarted; none changed which arcs the recreate prefers. GLS pushes
the recreate away from the long arcs the solution keeps, which is the standard escape in large VRPs.

## Expected effect

Smoke (fixed work, seeds 5101–5104, `GLS_A` 0.05 chosen from 0.02 / 0.05 on these four instances): u22a −1.6%
(3 of 4 seeds better), r19 +0.5% (3 of 3 worse), r22 and u20a ≈ 0. Expected on the screen: the urban
many-window instances −0.5 to −1.5%, the grouped ones possibly worse.

**Screen (fixed before the run, read once):** fixed work at judge level, all 82 instances of gen2, gen7, gen9,
gen11, gen12 and gen13, fresh seeds 5201–5202, `GLS_A` 0.05 against the release `16bea4d` (164 pairs).

- **Worked** if the pooled mean is < 0 with t ≤ −2 and no N group (200 < N ≤ 700, 700 < N ≤ 1000, N > 1000) is
  worse with t ≥ +2: then a confirmation on seeds 5203–5204, and the checks of the benchmark protocol.
- **Partial** if the pooled mean is not significant but one instance family is better with t ≤ −3: a gated
  iteration (gate by an instance property, never by test identity) as a new idea file.
- **Failed** otherwise.

## Implementation notes

- `glsOut[a]` / `glsIn[b]`: short per-customer lists (other end, count); lookups only for customers with
  penalized arcs. The penalty is added to `extra` in `fastSlot`, so the key stays ≥ the exact cost change and
  every lower-bound pruning stays valid (the penalty is ≥ 0).
- `GLS_A` 0 gives the release exactly (smoke: identical costs on the three seed-5101 instances).
- Size: ~1.5 KB more; comments must be trimmed before a release.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x226/g.cpp`, the release plus the GLS code; not kept).
- **Screen** (164 pairs, read once): all +0.0359% (se 0.0601, t +0.60); 200 < N ≤ 700 −0.022% (t −0.18),
  700 < N ≤ 1000 +0.087% (t +1.19), N > 1000 +0.012% (t +0.08); 0 infeasible. Families from −0.62% (k23) to
  +1.32% (k17); t ≤ −3: t21 (n 2) and p17 (n 8); t ≥ +3: m21 (n 2) and k17 (n 4). The target type did not
  repeat the smoke: u22 +0.31% (t +2.1), t22 +0.21%, u20 +0.74%, t20 −0.28%.
- **Verdict:** failed. By the letter of the rule "partial" (two families with t ≤ −3), but with 37 families the
  same number of families is as far on the worse side, and the same types disagree across generators (p17 −0.53%,
  u17 +0.32%, t17 +0.03%): no gate is supported, so no gated iteration.
- **Lessons:** penalties that only steer the recreate do not lead out of the basin: the exact acceptance rejects
  most of the steered moves, and the net effect is noise. The smoke result on u22a (−1.6%, 4 seeds) was a seed
  effect: 4 seeds on one instance are not a signal on the urban many-window type. A rule part that looks at the
  best of many families needs a correction for multiple comparisons. A real GLS would have to accept on the
  augmented cost (penalties in the objective), a much larger change.
