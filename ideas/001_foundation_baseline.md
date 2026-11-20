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

- **Commit:** `e52945a` (results/log.csv, idea 001, 2026-11-20T12:35)
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 160.00 | 0.6250 | 0.244141 | 0.07 |
| t04 | 3,492,883.41 | 0.7186 | 0.371081 | 0.01 |
| t06 | 130,189,784.45 | 0.2581 | 0.017190 | 0.01 |
| t12 | 86,124,513.76 | 0.2833 | 0.022740 | 0.09 |
| t18 | 275,368,875.22 | 0.2553 | 0.016639 | 0.22 |
| t24 | 2,707,587,469.66 | 0.0776 | 0.000467 | 0.04 |

  Sum of the 5 local scores: 0.4281 (out of 5).

  Cost breakdown (checker): t06 base 102.5M + km 27.7M, 48 cars/day; t24 base 1917M + km 791M, 504 cars/day;
  t12 base 8.7M + km 26.4M + **lateness 51.0M**, 6 routes of K = 11, 5.6 cars/day; t18 base 45.0M + km 94.1M +
  **lateness 136.3M**, 16 routes of K = 22, 15.9 cars/day.

- **Verdict:** worked. All tests are feasible, the tooling is in place and the runtime is under 0.25 s.
- **Lessons:**
  - The checker agrees exactly with `megjelenito.py`, both on costs (to the cent, with double P) and on
    violations (same violation count on a deliberately broken t12 output, same format errors). Reading P as a
    32-bit float changes X by at most 1.8 on t24 (out of 2.7·10⁹), so it does not matter. The checker reports
    the float version.
  - K = N singletons behave as predicted: t24 G/X = 0.078 (predicted ≈ 0.1). On t04 they still score 0.37,
    because there are only about 2 visits a day.
  - K-limited greedy: lateness is the largest cost item (59% on t12, 49% on t18). The greedy opens a new route
    only when nothing fits, so it packs long routes with many late visits and uses only 6 of 11 and 16 of 22
    routes. G/X is about 0.26–0.28, no better than t06 with singletons, so the prediction "much better" did not
    hold. Next steps: allow opening a route when it is cheaper, use the exact optimal τ, and add local search.
  - Of the three greedy orders, "decreasing travel time from the depot" was clearly best on both K-limited
    tests (t12: 86M vs 105M/119M; t18: 275M vs 420M/393M).
  - Optimal τ for a fixed sequence is cheap to compute exactly. The return time on day q is
    `max(τ + D_q, E_q)` (a composition of `max(x + t, a) + V` functions). Lateness is non-decreasing in τ, so
    the best τ is `max(T, max_q(E_q − M))`, and the route is feasible iff every `D_q ≤ M`. This is a candidate
    for a later idea.
  - Huge headroom on K = N tests: consolidation is the obvious next idea (G implies about 50–60 cars/day on t24
    instead of 504).
  - macOS cannot link `-static`, so `run_all.sh` uses the judge flags without `-static -s`.
