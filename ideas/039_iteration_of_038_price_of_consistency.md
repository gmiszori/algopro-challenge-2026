# 039 – Diagnostic: the price of consistency (per-day relaxation)

- **Parent:** 038 (code of `beef384`)
- **Date:** 2026-11-20

## Idea

Drop the one constraint that makes this problem special, that the routes are the same on every day: cut each
test into Q single-day instances (only that day's active customers, same K, C, M, V, T, tariffs, windows,
sub-matrices of d and t) and solve each with our own solver (10 s each). The sum Σ_q X_q is an approximate
lower bound of the consistent optimum (approximate because our per-day solutions are heuristic). Compare with
our consistent cost X and with G:

- price of consistency = X / Σ_q X_q − 1;
- if G < Σ_q X_q, the target is below even the relaxation → G is unreachable for anyone, stop worrying about
  that test; if G is well above Σ_q X_q, the consistent structure is where the points are.

Also compare the structure: per-day car-days and km of the relaxation vs ours (which part of the cost the
consistency inflates: fees = more cars per day, or km = longer days).

## Why

- 038: the final solutions are local optima for the classical moves; the remaining gap is structural. Before
  designing a structural move, measure where the structure costs: cars per day or km per day.
- The rare-visit tests have mostly one-day customers (t12: 361 of 467, t18: 610 of 911): the master
  sequence constrains them little, so a big price there would point at the few multi-day customers.
- Frequent-visit tests (t06, t24: 28 resp. 350 customers active every day) constrain a lot.

## Expected effect

Unknown (diagnostic). Decision: a price ≥ 3% on a test whose G lies between Σ_q X_q and X → design an idea that
attacks exactly the inflated part (e.g. day-specialised routes, or building the consistent routes from the
per-day solutions). A price < 1% → the gap to G on that test is not about consistency.

## Implementation notes

- `tools/split_days.py INPUT OUTDIR`: writes `OUTDIR/dQQ.in` (Q = 1, the active customers renumbered 1..n,
  K = min(K, n), G copied), no solver change.
- Run the normal non-EVAL build, seed 1, on every day of t06, t12, t18, t24 and g19 (4 parallel), check each
  output with `build/checker`, sum the costs, and break them down with `tools/analyze.py`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `tools/split_days.py` (no solver change), committed with this evaluation.
- **Results:** every day solved alone (seed 1, 10 s each, all 157 day instances feasible) vs our consistent
  solution (logged run `031b` of the code of `40e9b9b`; g19 seed 1):

| Test | Ours X | Per-day Σ X_q | Price | G | Ours car-days | Per-day | Ours km | Per-day km |
|------|------:|------:|------:|------:|------:|------:|------:|------:|
| t06 | 34.41M | 33.19M | +3.7% | 33.6M | 208 | 181 (−13%) | 17.31M | 18.52M |
| t12 | 25.76M | 23.75M | +8.5% | 24.4M | 190 | 156 (−18%) | 12.90M | 13.32M |
| t18 | 70.30M | 61.76M | +13.8% | 70.3M | 346 | 295 (−15%) | 37.89M | 35.51M |
| t24 | 214.51M | 193.28M | +11.0% | 210M | 1092 | 924 (−15%) | 108.39M | 104.64M |
| g19 | 28.86M | 26.23M | +10.0% | – | 374 | 314 (−16%) | 3.69M | 5.69M |

  Cars per day: ours are constant, every route runs every day (t12 7 on 26 of 27 days, t24 28, t06 8);
  the per-day solutions follow the day's load (t12 4–7, t24 22–25, t06 6–8). Our light car-days (≤ 3
  stops): t12 26, t06 18, t24 12.
- **Verdict:** worked (diagnostic): G lies between the per-day sum and our cost on every local test, and the
  price of consistency is almost entirely **car-days**, not km (the per-day km is even higher on t06, t12,
  g19).
- **Lessons:** the gap to G is the number of cars running per day. Our R&R produces routes that each take a
  geographic slice of every day, so every route runs every day; light days still pay a full fee for a car
  with 1–3 stops. Day-structured routes (a route that runs only on some days) are the structural target
  (→ 040).
