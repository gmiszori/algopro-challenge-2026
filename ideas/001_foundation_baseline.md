# 001 – Foundation: checker, scorer and a feasible baseline

- **Parent:** none
- **Date:** 2026-11-20

## Idea

Build the tooling we need for every later idea, plus the simplest solver that is always feasible:

1. **Local checker** (`tools/checker.cpp`): reads an input and an output and checks every hard constraint on
   every day, exactly as the PDF describes. It reports the total cost X (split into base, distance and lateness),
   the number of cars per day, G/X and the score `min(1, (G/X)^3)`. We cross-validate it against `evaluate()`
   in `task/megjelenito.py` on a few outputs.
2. **Run script** (`tools/run_all.sh`): compiles `src/utvonal.cpp` with the judge's exact flags, runs it on all
   local tests with a 10 s wall-clock limit, checks each output and appends one line per test to
   `results/log.csv` (timestamp, commit, idea, test, feasible, X, G/X, score, time). It also prints a summary
   table.
3. **Baseline solver** (`src/utvonal.cpp`):
   - Robust input parsing (about 20 MB input with two (N+1)² matrices → fast reader). The timer starts at
     program start.
   - A shared **route evaluator**: given τ and a customer sequence, it simulates all Q days and returns
     feasibility and cost. Later ideas reuse it.
   - **K = N and singletons feasible:** one route per customer, τ = max(T, a_i − t0i).
   - **Otherwise (K-limited tests):** greedy insertion. Sort customers by time window, then insert each one at
     the cheapest feasible position of an existing route, with the best τ from a small candidate set. Open a new
     route only if none fits and fewer than K routes exist. Fallback if this fails: retry with other orderings.

## Why

Every later idea needs a trustworthy cost and feasibility measurement, so they come first. One wrong feasibility
rule costs 0 points on a test. A feasible submission also confirms the output format with the judge and gives
the leaderboard a reference point.

## Expected effect

- All 5 local tests and the example produce feasible output, and the checker agrees with `megjelenito.py` to
  within float rounding.
- Scores are very low on K = N tests: t24 runs about 504 cars/day against a G/Q of 5.4M, so G/X ≈ 0.1 and the
  score is about 0.001. The K-limited tests (t12, t18) should be much better because they are forced to
  consolidate.
- Runtime is well under 1 s.

## Implementation notes

- The cost uses `double`. P_k is a 32-bit float in the statement. Read it as `float` and convert to `double`,
  then check whether the official checker's rounding matters (it should not affect rankings).
- Tariff k is decided **per day**: urban if any customer *active that day* is urban.
- Capacity: the departure load is Σe of the active customers. After each stop, load += f − e. Every value must
  be ≤ C.
- Duration: return time − τ ≤ M, waiting included.
- τ choice for a fixed sequence: lateness and the M constraint both depend on τ, and departing later can only
  reduce waiting. The baseline uses a simple candidate set (e.g. a_first − t0first, T, and a few shifts). Proper
  τ optimisation is left for a later idea.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:**
- **Lessons:**
