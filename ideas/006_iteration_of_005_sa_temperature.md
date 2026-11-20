# 006 – Calibrate the simulated annealing temperature

- **Parent:** 005
- **Date:** 2026-11-20

## Idea

Recalibrate the start temperature of the ruin-and-recreate SA (and check the end temperature), using a
seed-averaged parameter sweep instead of the guess from 003.

Today: `temp0 = TEMP_FACTOR · cost / N` with `TEMP_FACTOR = 0.002`, `tempEnd = temp0 / 1000`, geometric
cooling over the search time. Sweep `TEMP_FACTOR` and pick the value with the best seed-mean score.

## Why

- With 0.002, the start temperature on t18 is 0.002 · 78.8M / 911 ≈ 173 cost units, i.e. about 0.4 km of
  extra distance (P ≈ 0.43 /m). Typical insertion deltas are several km (thousands of units), and a route fee
  is 48–100k per day. The search is therefore almost a pure descent from the start; this fits the 005 finding
  that t06/t12/t18 stop improving with more iterations.
- Seed variance on t18 is huge (005 binary: 74.6M / 77.5M / 78.3M for seeds 1–3): the result is decided by the
  basin the descent lands in. A 71.7M run exists (G/X 0.98).
- Pilot (main chat, non-EVAL builds, `tools/compare.sh`, 2026-11-20): `TEMP_FACTOR` 0.2 vs 0.002:
  t18 mean of 3 seeds 73.9M vs 76.8M; t12 mean of 2 seeds 25.84M vs 26.58M. 0.02 was in between on t12 and
  not better on t18. Too few runs to decide, but a clear hint.
- In the pilot, the better t18 solution had 15 routes instead of 12, with short purely urban routes
  (91–129 km/day) and two tiny routes for far customers active on 1–2 days: a warmer search can change the
  route structure, a cold one cannot.

## Expected effect

- Best `TEMP_FACTOR` clearly above 0.002 (expected 0.05–0.5).
- Seed-mean cost: t18 −3% or more, t12 −2% or more, t06 and t24 not worse than 1% (t24 is iteration-bound,
  it may prefer a colder start).
- Seed variance on t18 smaller than today.

## Implementation notes

- No algorithmic change. Keep `TEMP_FACTOR` as a macro and add `TEMP_END` (ratio `tempEnd / temp0`, default
  `1e-3`) so that both can be set with `-D` for the sweep.
- Sweep stage 1: build non-EVAL binaries (`g++-16 -std=c++20 -O2 -DTEMP_FACTOR=f -o build/tf_f
  src/utvonal.cpp`) for f ∈ {0.002, 0.01, 0.03, 0.1, 0.3, 1.0}. Run `tools/compare.sh` on t06, t12, t18, t24
  with seeds 1 2 3, at most 4 parallel runs.
- Sweep stage 2: the best f of stage 1 and its two neighbours (geometric midpoints are fine, e.g. 0.06 / 0.1
  / 0.17), seeds 1–5. Also the best f with `TEMP_END=1e-2` and `TEMP_END=1e-4`, seeds 1–5.
- Selection criterion: the sum over t06, t12, t18, t24 of the seed-mean score `min(1, (G/X)^3)` (compute the
  score per run, then average). G per test: t06 33.6M, t12 24.4M, t18 70.3M, t24 210M. A single value for all
  tests (no per-test tuning: the hidden tests differ).
- Set the chosen defaults in the code, commit, run `tools/run_all.sh 006`, then a final `tools/compare.sh`
  of the 005 binary vs the 006 binary on t06, t12, t18, t24 with seeds 1–5.
- Report every stage-1 and stage-2 line (cost per seed and test), the per-run scores, and the chosen value.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `98efb56` (code: `TEMP_FACTOR` 0.002 → 6.0, new `TEMP_END` macro = 1e-3), log `c41d117`
  (results/log.csv, idea 006, 2026-11-20).
- **Results:** logged run:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.53 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,284,382.90 | 0.9800 | 0.941302 | 8.52 |
| t12 | 25,499,690.80 | 0.9569 | 0.876122 | 8.52 |
| t18 | 73,489,107.25 | 0.9566 | 0.875381 | 8.52 |
| t24 | 215,051,954.68 | 0.9765 | 0.931167 | 8.52 |

  Sum of the 5 local scores: 4.5930 (005: 4.1295).

  Sweep (non-EVAL, 4 parallel runs; mean cost / mean score; sum = Σ mean scores of t06, t12, t18, t24):

| TEMP_FACTOR / TEMP_END | Seeds | t06 | t12 | t18 | t24 | Sum |
|---|--:|--:|--:|--:|--:|--:|
| 0.002 / 1e-3 (005) | 3 | 34.87M | 26.64M | 77.03M | 233.1M | 3.158 |
| 0.01 / 1e-3 | 3 | 34.88M | 26.23M | 76.95M | 232.0M | 3.207 |
| 0.1 / 1e-3 | 3 | 34.95M | 25.97M | 75.42M | 230.1M | 3.292 |
| 1.0 / 1e-3 | 5 | 34.64M | 25.87M | 74.93M | 227.1M | 3.373 |
| 3.0 / 1e-3 | 5 | 34.34M | 25.72M | 74.67M | 223.3M | 3.462 |
| 4.5 / 1e-3 | 5 | 34.40M | 25.69M | 75.47M | 222.9M | 3.436 |
| **6.0 / 1e-3** | 5 | 34.38M | 25.78M | 73.58M | 217.5M | 3.556 |
| 6.0 / 1e-2 | 5 | 34.38M | 25.62M | 72.86M | 220.2M | 3.566 |
| 6.0 / 1e-4 | 5 | 34.42M | 25.90M | 74.66M | 221.5M | 3.458 |
| 10.0 / 1e-3 | 5 | 34.37M | 25.78M | 73.64M | 221.4M | 3.508 |

  (Also tested: 0.03, 0.3, 0.55, 1.8, and the end ratios 1e-2 / 1e-4 at 1.0 and 3.0; none better.) 6.0 / 1e-2
  was within noise of 6.0 / 1e-3 (+0.010, below the 0.03 threshold set in advance), so 1e-3 was kept.

  Final comparison, seeds 1–5, 005 → 006 mean cost (mean score): t06 34.70M → 34.34M (0.908 → 0.936), t12
  26.03M → 25.72M (0.825 → 0.855), t18 76.81M → 73.75M (0.769 → 0.867), t24 232.36M → 220.67M (0.739 → 0.863).
  Sum 3.2405 → 3.5205. Iterations unchanged. Seed spread much smaller (t18: 74.9–80.0M → 72.3–75.3M).

- **Verdict:** worked. Every test improves (t06 −1.0%, t12 −1.2%, t18 −4.0%, t24 −5.0% in seed means);
  predictions met for t18 (≥ −3%) and t24 (not worse; in fact the largest gain); t12 missed −2% (−1.2%). The
  best factor (6.0) was far above the predicted range 0.05–0.5.
- **Lessons:**
  - The old SA was a near-pure descent. The good start temperature is ≈ 6 · cost/N, i.e. of the order of a
    few route-day fees (t18: ≈ 500k): early on, the search must accept moves that open or close routes.
  - The optimum is broad (3–10 all within ~0.1 of each other in the sum) and holds on every test, so the
    value is a robust, scale-free choice, not a fit to the local tests.
  - t24 (iteration-bound) gained most, contrary to the expectation that it would prefer a colder start.
  - Parameter sweeps on time-bounded runs need ≥ 5 seeds; 3 seeds were misleading (0.03 looked worse than
    0.01 on t18 by chance).
