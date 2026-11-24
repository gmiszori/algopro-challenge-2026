# 200 – Set partitioning over a denser route pool, realistic time

- **Parent:** 199 (set partitioning over the three runs)
- **Date:** 2026-11-24

## Idea

As 199, but the pool also holds the routes of the current solution every `E` iterations in the second half of each run while its cost is within `X`% of that run's best, and the search has only 0.3 s. For larger N (single run) the same.

## Why

199 gained 0.081% with only new-best routes, positive on every type, at 60 s of search. The cost of the method is about 0.3 s of 9.9 s (about 0.02% in cost by the 2×-compute rule), so a gain of about 0.1% would be net.

## Expected effect

−0.1 to −0.2% on N ≤ 700, 0 to −0.1% on larger N (032 found −0.03% on t24).

## Implementation notes

Offline pre-test as 199 (0.3 s limit, best of the DFS so far counts, also a 60 s run for the potential): pool variants p1 (E 100, X 1%), p2 (E 50, X 2%), p3 (E 25, X 1%); 55 instances (small 33 as three runs of 193, large 22 single run), seeds 2501–2502.
Rule, fixed before the run: a set (small / large) goes on to a solver version if the best variant at 0.3 s gains at least 0.10% on the mean and no type is worse (it cannot be worse: the result is the minimum). The solver version is then
measured against 193 on the development set and confirmed on gen11 (small) with fresh seeds by the usual rule (t ≤ −2, no type worse with t ≥ 2), since the time it takes from the search is a cost the pre-test does not show.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
