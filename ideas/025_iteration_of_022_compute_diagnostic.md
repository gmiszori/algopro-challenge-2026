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

- **Commit:** `b458073` (`INIT` warm start, non-EVAL only; kept as a measurement aid). Measured binary: the
  non-EVAL build of `b458073` (= `2b6bb46` decisions with `INIT` unset). No logged run (no decision change).
- **Results:** default decision-identical (15/15 `cmp`, `FIXED_ITERS=3000`). Seeds 201–205, mean cost per
  budget (`SLOW` 4 / 1 / 0.5 / 0.1 = ¼× / 1× / 2× / 10×), paired change ± se, mean iterations at 1×:

| Test | ¼× | 1× | 2× | 10× | ¼× → 1× | 1× → 10× | Iters 1× |
|------|---:|---:|---:|---:|---:|---:|---:|
| t12 (K = 11) | 25.52M | 25.38M | 25.54M | 25.21M | −0.54 ± 0.54 | −0.68 ± 0.34 | 106k |
| t18 (K = 22) | 72.43M | 71.31M | 71.46M | 70.89M | −1.54 ± 0.51 | −0.59 ± 0.55 | 81k |
| t24 | 220.13M | 216.27M | 213.01M | 207.19M | −1.75 ± 0.75 | **−4.17 ± 0.90** | 27k |
| g20 (urban, many windows) | 54.67M | 52.49M | 52.20M | 51.44M | **−3.96 ± 0.73** | −1.99 ± 0.34 | 22k |
| g21 (K = 35, N = 1420) | 164.02M | 159.69M | 157.96M | 155.78M | −2.63 ± 0.50 | −2.44 ± 0.44 | 39k |
| g22 (urban, many windows) | 78.26M | 75.44M | 73.32M | 72.03M | −3.59 ± 0.87 | **−4.49 ± 0.86** | 16k |
| g23 (rural, rare) | 87.76M | 85.52M | 85.21M | 83.57M | −2.48 ± 1.67 | −2.24 ± 0.92 | 68k |

  Seed sd at 10×: t12 **0.06%** (all 5 seeds end at 25.20–25.22M), g22 0.50%, t24 0.55%, t18 1.01%.

  Warm restart (second `SLOW=1` run from the first one's output, same seed; all 35 outputs feasible), paired
  vs the single 1× run and vs one 2× run (the same total compute):

| Test | Warm restart | vs 1× | vs 2× |
|------|---:|---:|---:|
| t12 | 25.25M | −0.50 ± 0.33 | −1.12 ± 0.58 |
| t18 | 71.23M | −0.11 ± 0.07 | −0.32 ± 0.64 |
| t24 | 214.03M | −1.03 ± 0.35 | +0.50 ± 0.94 |
| g20 | 52.26M | −0.45 ± 0.19 | +0.11 ± 0.35 |
| g21 | 158.15M | −0.96 ± 0.26 | +0.13 ± 0.53 |
| g22 | 74.03M | −1.85 ± 0.40 | +0.97 ± 0.79 |
| g23 | 85.22M | −0.34 ± 0.30 | +0.02 ± 0.68 |

- **Verdict:** worked (diagnostic). The prediction holds: the big types (t24, g20–g23) are compute-bound
  (¼× → 1× −1.8 to −4.0%, 1× → 10× −2.0 to −4.5%); the K-limited mid-size tests t12/t18 are basin-bound
  (≤ 0.7% from 10× compute, t12 converges to one value).
- **Lessons:**
  - Compute is the lever on the big types, which are most of the judge's weak tests (19–23): judge speed
    (¼×) to local speed (1×) alone is worth 2.5–4% of cost there, ≈ 8–12% of score per test. Idea A (all
    cores) pays if the judge measures wall-clock time.
  - t12 (judge 12, 0.86) is a basin problem: 10× compute and every seed give the same 25.2M (G = 24.4M).
    Only a structural change (B: infeasible space, C: crossover) can move it; more iterations cannot.
  - A reheated warm restart equals one run of the same total compute (|t| ≤ 1.2 everywhere, except t12
    −1.1%, t = −1.9): restarting from the best solution adds nothing beyond its iterations. For A this means
    independent workers that periodically adopt the global best should get about the compute gain; for C
    the value must come from the mixing itself, not from re-annealing.
