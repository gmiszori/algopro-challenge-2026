# 230 – Deadline continuation: solve with later deadlines first

- **Parent:** none (new direction; uses the relaxation diagnostic of 228)
- **Date:** 2026-11-26

## Idea

The first `HOMO_F` (0.5) of the search solves the instance with every deadline `HOMO_H` seconds later (construction and the usual
runs), the rest is one ruin-and-recreate run from that solution with the true deadlines (new temperature schedule). The deadlines do
not affect feasibility, so the relaxed solution is a valid start. A continuation (homotopy) method: the relaxed landscape has
fewer car-days (every deadline +1 h: −4 to −10%), the second phase repairs the lateness.

## Why

The urban many-window type (tests 20, 22) is our largest method gap (10× compute −1.6%) and nothing has helped. External pre-test
(2026-11-26, base binary, half the work on the instance with b + H, then half from that solution via `INIT`, against the base at full work,
same seed): type 20/22 with H = 3600: k20a −0.97% / −1.50%, k20b −0.94%, k22a −0.96%, k22b −0.24%, p20a −0.57%, p20b +0.73%,
p20c −0.46%, p20d −0.86% (8 of 9 better, mean about −0.64%); other types mixed: k16a +0.8% / +1.8%, k17a ±0 / +0.3%, k23a +0.3%.

## Expected effect

Type 20/22 −0.5%; other types worse, so a gate by instance features is needed.

## Implementation notes

`solve()` → `solveRun(searchEnd)`; the new `solve()` adds `HOMO_H` to every `b`, runs `solveRun` until the switch, restores `b`, clears
the singleton cost memo, rebuilds the routes and runs `ruinAndRecreate` to `SEARCH_END`. With `HOMO_H` 0 the decisions are identical to
the release (fixed work, k17a seed 5: same cost). On for K >= N and N > `RESTART_N` only (the pool of 210 and the three runs are left alone).

**Rule (fixed in advance).**
Stage 1 (exploration, decides H and the gate): gen12 + gen13 instances with K >= N and N > 700, seeds 2281 and 2282 against the base
runs of 228, H = 3600 (`h36`) and 1800 (`h18`). The gate is one of three instance features, fixed in stage 1 by the per-type results:
(a) none, (b) urban share >= 0.7, (c) number of distinct time windows above a threshold. Stage 2 (decides): fresh instances of the
large types 16, 17, 19, 20, 22, 24, 25 from `tools/gen.py` with new generator seeds (2 per type, gen_suite12 parameters), seeds 2301–2303,
gated variant against the base: adopt if the pooled mean over all of them is at most −0.08% with t <= −2.0, the gated types at most
−0.2%, no type worse with t >= 2.5, no invalid output. Then the checks, `run_all.sh`, fuzz 40, ten submissions.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `46da96c` (macros `HOMO_H`, `HOMO_F`, off by default); reverted after stage 1.
- **Results:** stage 1, fixed work at judge level, the 32 gen12 + gen13 instances with K >= N and N > 700, seeds 2281 and 2282, against the
  base runs of 228 (64 pairs per variant, no invalid output):

  | Variant | Mean | se | t | Per type |
  |---|--:|--:|--:|---|
  | H 3600 | +0.473% | 0.139 | +3.40 | worse on every type: 16 +0.52%, 17 +0.40%, 19 +0.59%, 20 +0.20%, 22 +0.08%, 25 +1.50% |
  | H 1800 | +0.252% | 0.138 | +1.83 | 16 +0.66% (t +2.8), 19 +0.53%, 20 +0.02%, 22 +0.57%, 23 −0.68% |

- **Verdict:** failed: no gate can save it, type 20/22 is not better either. Stage 2 not run; code reverted.
- **Lessons:** the external pre-test (8 of 9 type-20/22 instances better, mean −0.64%) was one seed per instance against one base seed: a
  seed-level fluke, the base's own seed spread is about 0.5%. Half the search spent on a different landscape is not repaid: the relaxed
  solution costs about twice the final under the true deadlines (k20a: 143.8M → 69.6M), the second half is mostly repair.
