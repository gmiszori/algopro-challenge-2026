# 025 – Diagnostic: how much does compute buy per instance type?

- **Parent:** 022
- **Date:** 2026-11-20

## Idea

No change to the solver's decisions. Measure how the current solver (`2b6bb46`) scales with compute on every
big instance type, and whether a warm restart (a second, freshly annealed run started from the first run's
result) gains anything:

- time budget ¼× / 1× / 2× / 10× = `SLOW` 4 / 1 / 0.5 / 0.1. `SLOW` is read with `atof`, so fractions
  already work: 0.1 = a 100 s run with every phase scaled by 10.
- warm restart: a second `SLOW=1` run whose start is the first `SLOW=1` run's output (environment variable
  `INIT=FILE`, non-EVAL builds only); construction is skipped, the R&R anneals from the start temperature
  6 · cost/N again. Its compute-matched reference is `SLOW=0.5` (one run of twice the budget), which is the
  only reason the 2× column is measured.
- tests: t12, t18, t24, g20, g21, g22, g23; seeds 201–205.

## Why

The R&R loop is tuned out (012, 013, 018, 019, 023, 024 failed); the gains of the last day came from speed
(005, 014) and from the start (022). To choose the next big lever we need to know, per type:

- **compute-bound** (large 1× → 10× gain): more compute pays → idea A (all cores, if the judge measures wall
  time) is the lever, and also explains the judge's ¼-speed losses.
- **basin-bound** (small 1× → 10× gain on a type that is weak on the judge): the search is stuck, more
  iterations do not help → idea B (search through infeasible space) and idea C (population + crossover) are
  the levers.
- warm restart vs a single run of the same total compute (`SLOW=0.5`): if a reheated second anneal
  beats one long anneal, restarts / multiple trajectories (C, or A with independent workers) add value beyond
  raw iterations.

## Expected effect

Prediction from 017 (`SLOW` 4 → 1 → 0.25 on seeds 1–3): the big generated types gain 2–5% from ¼× → 1× and
1–3% from 1× → 4×. Expect 1× → 10× gains of 2–4% on g20/g22/g17-like types and t24, ≤ 1% on t12/t18 (K-limited,
basin-bound). Warm restart: within ±0.5% of `SLOW=0.5`.

## Implementation notes

- `INIT` (non-EVAL only, `#ifndef EVAL`): in `solve()`, if `getenv("INIT")` is set, read that file in the
  output format (`R`, then R lines `τ m c_1 … c_m`), build one `GRoute` per line from the sequence (`seq`),
  call `rebuild` on each (abort with a message on stderr if one is infeasible or a customer is missing /
  duplicated), skip the split and insertion starts, and call `ruinAndRecreate(start, SEARCH_END, out)`
  directly. Nothing else changes; with `INIT` unset the code path, including every `rng` draw, is identical.
- Verification: default build decision-identical (`-DFIXED_ITERS=3000`, `cmp` stdout on t04, t06, t12, t18,
  t24, `SEED` 1–3). One `INIT` run on t12 and g22 (`SLOW=4`) whose output passes `build/checker` and whose
  final cost is ≤ the INIT file's cost (the best solution is never worse than the start).
- Runs (one solver process per core, ≤ 4 at a time, holding `build/bench.lock`): the non-EVAL binary, `SEED`
  201–205, `SLOW` ∈ {4, 1, 0.5, 0.1}; then the warm restart with `INIT` = the `SLOW=1` output of the same
  test and seed, same `SEED`, `SLOW=1`. Total ≈ 7 · 5 · (2.5 + 10 + 20 + 100 + 10) s / 4 ≈ 21 min.
- Report: table of the mean cost per test for each budget, the relative changes ¼→1, 1→10, and warm restart
  vs 1× and vs `SLOW=0.5`; mean iterations.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
