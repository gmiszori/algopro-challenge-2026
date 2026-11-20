# 035 – Sampled-day insertion in the hot phase

- **Parent:** 031 (code of `44162ac`)
- **Date:** 2026-11-20

## Idea

During the first part of the search (`elapsed < t0 + SAMPLE_FRAC · (end − t0)`), `reinsert` picks the position
of a customer c in each candidate route by evaluating only a sample of c's active days: every `SAMPLE_S`-th day
of `daysOf[c]` from a random offset (customers with ≤ `SAMPLE_S` days are evaluated exactly). The sampled
increase is scaled by nd / nd_sampled. The chosen position is then evaluated **exactly** (all of c's days,
feasibility, τ), and the routes are compared by their exact increases. If the sampled position is infeasible
on an unsampled day, that route gets the full exact scan. Insertion itself (`insertCustomer`) and the SA
acceptance stay exact, so the solution cost is always exact; only the position choice is approximate.

## Why

- Cost trajectory (seed 1, full speed): t24 best 234.1M at 1.5 s, 218.2M at 4.5 s, 216.0M at 6.5 s, 215.7M at
  9.5 s; g22 likewise flat after ~7 s. The descent happens in the hot phase, where position precision matters
  least; compute is the lever (025, 030) but per-iteration work is fixed by the design (031, 034).
- The slot work of one insertion is ∝ the number of c's days: t24 customers are active on ~13 days, g20/g22 on
  ~8. Sampling every 3rd day cuts the hot phase's slot work ~3× for them; rare customers (t12/t18) are
  unaffected (no harm, no gain).

## Expected effect

Hot-phase iterations ×1.5–2.5 on t24/g20/g22; final cost −0.5 to −1.5% on t24 and the big generated types;
t12/t18 neutral.

## Implementation notes

- Macros `SAMPLE_S` (default 0 = off, decision-identical; test 3) and `SAMPLE_FRAC` (default 0.5).
- `bestInsertImpl` gets a day subset: the days of c it evaluates (`cd`) and the mask `maskC` come from a
  global `evalMask` (all ones when exact). Days of c outside the mask are treated like the days where c is
  inactive (old cost, old Eq). It also gets `onlyP` (evaluate only that position; the duplicate-position skip
  must not skip it).
- `reinsert` in sampling mode: per candidate route: sampled scan (bound = exact best so far · nd_s / nd) →
  position p → exact evaluation at `onlyP = p` with bound = exact best so far; INF because of an unsampled
  infeasible day → full exact scan of that route. The new-route (singleton) option is unchanged.
- Smoke test (one 10 s run on t24 and g22, iteration count and cost), then screening: full speed, seeds
  301–310, t24, g20, g22, g23, t18, paired vs `SAMPLE_S=0`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
