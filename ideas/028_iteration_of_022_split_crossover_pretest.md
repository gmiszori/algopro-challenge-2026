# 028 – Split crossover (HGS-lite), pre-test

- **Parent:** 022 (uses the split DP of 021 and the `INIT` warm start of 025)
- **Date:** 2026-11-20

## Idea

Mix two good solutions from different basins: build each parent's giant tour, apply OX crossover to the two
tours, split the child exactly with the DP of 021 (respecting K), then "educate" it with a short R&R burst.
A full HGS-lite would keep a population of 4–8 individuals (insertion and split starts), pick parents by
binary tournament on cost plus diversity, and replace the worst or most similar individual.

**This idea is only the pre-test**, at equal time: does *child + burst* beat *better parent + the same burst*?
The population is built (as a later iteration) only if the answer is yes.

## Why

- 023 showed that the split as a *move* is useless: R&R already keeps the route boundaries near optimal for
  the current order. The value of a crossover is different: it combines route structure from two basins,
  which R&R (local, one trajectory) never does.
- 022 showed that the start basin matters a lot when K binds (t18 −2.5% from a better start); a crossover
  child is another way to reach a new basin.
- Risk: at judge speed the big tests run only 3–16k iterations in total (017), so each burst is expensive and
  a population gets few generations. The pre-test measures this before the full build.

## Expected effect

On at least two of t18, t24, g21, g22 the child + burst is ≥ 0.5% cheaper than the better parent + burst
(paired over pairs × burst seeds, t ≤ −2). If not, the full population is not built.

## Implementation notes

Non-EVAL only, macro-free (environment variables, like `INIT`), so the default decisions are untouched (`cmp`
check as usual).

- **Giant tour of a parent** (a solution file in the output format): order its routes by the depot angle
  `atan2(cy, cx)` of the route's centroid (mean customer coordinates; the depot is the origin); concatenate
  the routes' sequences in that order.
- **OX crossover** of tours A and B (permutations of 1..N): two random cut points i < j; the child keeps
  A[i..j] at the same positions; the remaining positions, starting after j and wrapping around, are filled
  with the customers not yet in the child in the order they appear in B starting after j (wrapping).
- **Split**: `splitTour(child, routes)` (021; it respects K when K < N, unlimited count otherwise; stops at
  `SPLIT_MAXLEN`). If no feasible split exists, report it and fall back to the better parent (count these).
  `splitTour` and its helpers are inside `#if SPLIT_START`; that stays as it is (default 1).
- **Burst**: `ruinAndRecreate(start, elapsed() + BURST, out)` with BURST from the environment (scaled
  seconds) and the start temperature `BURST_TEMP · cost / N` (environment, default = `TEMP_FACTOR`), end
  temperature `TEMP_END` times that as usual. For this, `ruinAndRecreate` gets the temperature factor as a
  parameter (default call unchanged → decision-identical).
- Environment: `XOVER=fileA,fileB` → child start (parents read like `INIT`), `INIT=file` → parent start;
  either one skips the construction. Print on stderr: the parents' costs, the child's split cost and route
  count, the cut points.
- **Pre-test runs** (`SLOW=4`, holding the bench lock, ≤ 4 processes): parents = the 025 outputs at `SLOW=1`
  (seeds 201–205) of t18, t24, g21, g22; pairs (201, 202), (203, 204), (205, 201); for each pair the better
  parent is A. Bursts: BURST ∈ {1.0, 2.5} scaled seconds, BURST_TEMP ∈ {6 (hot, as the main run), 0.05
  (about the main run's temperature at 70% of its schedule)}; burst seeds 1–3 (`SEED`; the crossover cut
  points come from the same RNG, so each seed is a different child). Compare per (test, pair, seed, config):
  child + burst vs A + burst (A started with `INIT`, same `SEED`, same burst). Report paired mean ± se, the
  raw child split cost vs A's cost, and how often the split was infeasible.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `279a698` (branch `worktree-agent-a3bb2bbbc6ae96fdb`, not merged; non-EVAL only, default
  decisions untouched).
- **Results:** pre-test as specified (`SLOW=4`, parents = 025 `SLOW=1` outputs, pairs (201, 202),
  (203, 204), (205, 201), burst seeds 1–3, 288 runs). Raw child (OX + split) vs the better parent:
  t18 +10.4%, t24 +6.8%, g21 +10.1%, g22 +12.3% (no infeasible split). After the burst, child + burst vs
  better parent + the same burst (9 pairs per cell, mean ± se, t, child wins):

| Test | 1.0 s, temp 6 | 1.0 s, temp 0.05 | 2.5 s, temp 6 | 2.5 s, temp 0.05 |
|------|------:|------:|------:|------:|
| t18 | +1.76 ± 0.63 (t +2.8, 1/9) | +1.44 ± 0.60 (0/9) | +1.75 ± 0.66 (1/9) | +1.39 ± 0.61 (0/9) |
| t24 | +2.58 ± 0.54 (t +4.8, 0/9) | +2.35 ± 0.61 (0/9) | +2.26 ± 0.53 (1/9) | +2.28 ± 0.60 (0/9) |
| g21 | +2.77 ± 0.36 (t +7.6, 0/9) | +2.34 ± 0.40 (0/9) | +1.60 ± 0.35 (0/9) | +1.88 ± 0.37 (0/9) |
| g22 | +5.24 ± 1.03 (t +5.1, 0/9) | +4.88 ± 1.04 (0/9) | +3.45 ± 0.73 (0/9) | +4.09 ± 1.03 (0/9) |

  The parent + burst mostly returns the parent unchanged (it is already converged at that temperature).
- **Verdict:** failed (the child is worse in 142 of 144 cases; the population is not built).
- **Lessons:** OX on angle-ordered giant tours destroys the route structure (+7–12%), and a burst of the
  same R&R cannot repair it to the parent's level in judge-scale time. Crossover of this kind does not pay
  with our compute budget.
