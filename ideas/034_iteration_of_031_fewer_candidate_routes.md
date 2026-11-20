# 034 – Fewer candidate routes per reinsertion

- **Parent:** 031 (code of `44162ac`, no `SLOW` emulation)
- **Date:** 2026-11-20

## Idea

`reinsert` evaluates the best position in up to `CAND_ROUTES = 20` routes (the distinct routes of the 40
nearest neighbours). Lower it to 4, 6 or 10, so each iteration is cheaper and the search makes more iterations
in the same time.

## Why

- Compute is the lever on the big tests (025: 10× compute −2 to −4.5%; 030: half the compute = −3 judge
  points), and micro-optimisation is exhausted (031).
- Measured rank of the winning route in the candidate order (full run, 4 tests): the first candidate wins
  67–83% (t12, t18, t24), 29% (g22); within the first 5: 99.9% t12, 98.9% t24, 99.9% t18, 91.7% g22; within
  8: ≥ 99.5% everywhere. t24 has only ~28 routes, so 20 candidates is nearly all of them.
- 007 tested 6 and 10 at full speed on 2–3× slower code with `RUIN_MAX 20`: alone it helped, on top of
  `RUIN_MAX 40` it added only +0.008 (local sum). The question is open again now that compute is known to
  be the main lever.

## Expected effect

Iterations ×1.3–2 on t24/g20–g23; cost −0.5 to −1.5% on the big types; t12/t18 neutral.

## Implementation notes

`CAND_ROUTES` is already a macro. Build `-DCAND_ROUTES=4/6/10`; smoke test (one 10 s run per binary on t24,
cost printed and checked feasible), then screening: full speed, 10 seeds (301–310), t24, t18, g20, g21, g22,
g23, `tools/compare.sh` + `tools/score.py`, PAR 4. Keep the best value only if no test is worse with t ≥ 2.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (macro values only, code of `44162ac`).
- **Results:** smoke test (seed 1, full speed, one run per value; all feasible):

| `CAND_ROUTES` | t24 cost | t24 iterations | g22 cost | g22 iterations |
|---:|---:|---:|---:|---:|
| 4 | 215.97M | 31,664 | 73.13M | 21,105 |
| 6 | 213.85M | 30,139 | 73.45M | 18,056 |
| 10 | 213.70M | 30,370 | 74.17M | 19,263 |
| 20 | 215.90M | 30,302 | 73.23M | 19,579 |

- **Verdict:** failed (the premise is false: 4 instead of 20 candidates gives only +4% iterations on t24 and
  ±10% noise on g22, so there is no compute to win; the screening was not run).
- **Lessons:** the later candidate routes are already cut cheaply by the lower bound `sumLB`; the cost of an
  iteration is the slot evaluation in the first few candidates, which are needed (they hold 92–100% of the
  winners). Fewer iterations per second is not where the cost lies: the insertion work per removed customer is
  essentially fixed by the design.
