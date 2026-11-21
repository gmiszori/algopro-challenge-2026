# 048 – More recreate orders (farthest / closest to the depot first)

- **Parent:** 046 (code of `184b939`)
- **Date:** 2026-11-21

## Idea

The recreate reinserts the removed customers in one of two orders (random, or most active days first, 50/50).
SISR (Christiaens & Vanden Berghe) draws from random, demand, far-from-depot and close-to-depot orders. Add
"farthest from the depot first" and "closest first" (by d(0, c) + d(c, 0)); the four orders are drawn with equal
probability (`RC_ORDERS=4`).

## Why

- Diversity of recreate orders is cheap (a sort of ≤ 40 customers) and changes which structures the greedy
  insertion builds: far customers first seed the route shapes, close ones first fill the depot area.
- Weak judge tests (17, 20, 22: big, urban) are compute-bound; better quality per iteration helps as much
  as more iterations.

## Expected effect

−0.3 to −1% on the big tests if the orders add useful diversity; neutral otherwise.

## Implementation notes

- Macro `RC_ORDERS` (default 2 = today, decision-identical: the default keeps the old `urand() < 0.5` draw).
- Screening per CONCEPT rule 7: 5 seeds (601–605) on g22, g20, t24, t18, g23, g19, paired vs default.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
