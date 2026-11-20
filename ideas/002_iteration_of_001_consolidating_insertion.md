# 002 – Consolidating cheapest insertion with exact τ, for every test

- **Parent:** 001
- **Date:** 2026-11-20

## Idea

Replace both baselines of 001 (singletons for K = N, "open a route only if nothing fits" greedy for K-limited)
with one construction that is used on every test:

1. **Exact optimal τ.** For a fixed sequence the return time on day q is `max(τ + D_q, E_q)`: every leg is a
   function `x ↦ max(x + t, a) + V`, and compositions of these keep that form. Lateness is non-decreasing in τ
   and the route is feasible iff `D_q ≤ M` and `τ ≥ E_q − M` for every running day q. So the best τ is
   `τ* = max(T, max_q(E_q − M))`, and a route's cost becomes a function of its sequence alone.
2. **Cheapest insertion with real costs.** Insert the customers one by one, in a given order. For each
   customer, evaluate every position of every route by the exact change in total cost: fixed fee on days the
   route starts running, urban/rural tariff switch, km over the allowance and lateness, all per day at the new
   τ*. Also evaluate **opening a new singleton route** (if fewer than K routes exist). Take the cheapest option.
3. **Multi-start.** Repeat the construction with different customer orders (farthest from the depot first,
   by time window, by deadline, then random noisy farthest-first orders) until ~8.5 s, and keep the best. On
   K-limited tests, if no order produces a feasible solution, fall back to the 001 rule (open only when
   nothing fits). Singletons stay as a last-resort fallback when they are feasible.

## Why

The fixed fee S (≈ 44–100k per running car per day) dominates the cost. On K = N tests 001 runs one car per
visit (t24: 504 cars/day; G implies ~54). Inserting into an existing route costs only the extra km and
lateness on the customer's active days, plus S on days the route did not run before; that is usually far
cheaper than S on every active day. On K-limited tests 001 never compared "open a route" with "squeeze in",
so it produced lateness worth 50–60% of the cost; the real-cost comparison fixes that. Exact τ removes the
crude candidate set of 001.

## Expected effect

- All tests feasible, runtime ≤ 9 s.
- t24 cars/day 504 → under 100, G/X > 0.5. t06 G/X > 0.5.
- t12 and t18: lateness share far below 50%, G/X > 0.4.
- Local sum of scores well above 0.43 (target > 1.0).

## Implementation notes

- Per route keep: the sequence, the per-day active subsequences, per day `E_q` and the cost at the current τ.
- Inserting c only changes the subsequences of c's active days. New τ* = max(τ of the other days, E_q − M of
  c's new days). τ* never decreases on insertion (triangle inequality). If τ* grows, the other days must be
  re-costed at the new τ; memoise that per (route, τ) during the position scan.
- Day evaluation: pass 1 (capacity, `D_q ≤ M`, `E_q`), pass 2 (cost at τ). O(active customers of that day).
- Complexity per construction ≈ N × (total positions) × (active days of c) × (day length): for t24 about
  1263 × 1263 × 15 × 10 ≈ 2.4·10⁸ → well under a second, so several starts fit.
- Risk on K-limited tests: opening routes when cheaper may use up all K routes early; then later customers do
  not fit. Mitigated by the fallback.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `822eb3b` (results/log.csv, idea 002, 2026-11-20)
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.79 |
| t04 | 2,536,507.25 | 0.9896 | 0.968976 | 8.52 |
| t06 | 37,701,891.82 | 0.8912 | 0.707829 | 8.52 |
| t12 | 36,053,631.84 | 0.6768 | 0.309972 | 8.51 |
| t18 | 132,616,514.26 | 0.5301 | 0.148961 | 8.49 |
| t24 | 533,537,647.33 | 0.3936 | 0.060977 | 8.50 |

  Sum of the 5 local scores: 2.1967 (001: 0.4281).

  Cost breakdown (checker): t06 base 13.1M + km 21.3M + lateness 3.3M, 6 cars/day (001: 48); t12 base 10.9M +
  km 17.8M + lateness 7.3M, 6 cars/day; t18 base 41.2M + km 68.9M + lateness 22.5M, 15 cars/day; t24 base
  144.8M + km 258.2M + lateness 130.6M, 38 cars/day (001: 504).

  Multi-start effect (first start → best start): t06 43.2M → 37.7M (best of 4388 starts), t12 42.6M → 36.1M
  (685 starts), t18 139.0M → 132.6M (325 starts), t24 533.5M → 533.5M (104 starts, the first was best).

- **Verdict:** worked. The local sum rose 5×. Predictions: t24 cars/day < 100 ✓ (38), but G/X 0.39 < 0.5 ✗;
  t06 G/X 0.89 ✓; t12/t18 lateness share 20% / 17% ✓, G/X 0.68 ✓ / 0.53 ✓; local sum > 1.0 ✓.
- **Lessons:**
  - Consolidation was the main lever. Comparing "open a route" with "insert" by real cost fixed the lateness of
    001 on the K-limited tests (t12 lateness 51M → 7.3M).
  - Now km over the allowance and lateness dominate, especially on t24 (km 258M + lateness 131M vs fees 145M).
    It uses fewer cars than G implies (38 vs ~54/day), so its routes are too long and too late. Greedy insertion
    cannot undo early decisions → next: local search / ruin-and-recreate.
  - The spread between construction runs is large (5–15%), another sign that improvement moves will pay off.
  - On t24 one construction takes ~0.08 s; a ruin-and-recreate step that reinserts only a few customers is far
    cheaper, so thousands of iterations will fit.
  - On macOS the first run of a freshly built binary can take 0.3–1.5 s longer (the example once hit the 10 s
    timeout in an uncommitted run). The loop stops at 8.5 s; keep this margin.
