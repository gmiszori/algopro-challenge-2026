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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
