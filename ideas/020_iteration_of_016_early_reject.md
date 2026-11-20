# 020 – Stop a recreate that can no longer be accepted

- **Parent:** 016 (independent of 018/019)
- **Date:** 2026-11-20

## Idea

Draw the SA acceptance threshold **before** the recreate: `limit = curCost − temp · log(u)`. During the
recreate, after each reinsertion, if the current total cost (`totalCost(cur)`, the sum of the route totals,
including the partly rebuilt solution) is already `≥ limit`, stop: the iteration is rejected and undone
exactly as now. Accept at the end iff `newCost < limit` (the same test as now).

## Why

- Big tests are time-bound: `SLOW` 1 → 4 costs 2–5% on every big generated type (017) and ~3% on t24.
- 20–45% of the iterations are rejected (`SLOW=1`, seed 1: g22 29%, g17 40%, g11 45%, g23 19%), and in the
  cold final phase, where the final quality is decided, probably more. A rejected iteration currently runs
  its whole recreate. If the partial cost passes the limit halfway, the rest is wasted.
- An insertion cannot lower the cost, except when an urban customer switches a rural route-day to the urban
  tariff and that day is short (cost `S1 + P1·max(0, D − D1)` below `S0 + P0·max(0, D − D0)`); every other
  delta is ≥ 0 (triangle inequality, lateness and τ never decrease). So stopping at `partial ≥ limit` is exact
  except in that rare case, which is measured (see below).

## Expected effect

Iterations +10–25% on the big tests at both speeds (most where rejections are frequent). t24 and the big
generated instances −0.5–1% at `SLOW=4`; small tests unchanged.

## Implementation notes

- In `ruinAndRecreate()`: currently `if (ok && newCost < curCost - temp * log(max(1e-300, urand())))`. Move the
  draw before the recreate: `double limit = curCost - temp * log(max(1e-300, urand()));` drawn right after
  `ruin()` and the removal (before the order shuffle/sort draw — this changes the random stream, so the
  decisions are not identical to 016; that is accepted). In the reinsert loop, after each successful
  `reinsert(c)`: `if (totalCost(cur) >= limit) { ok = false; break; }` (behind a macro `EARLY_REJECT`, default
  1; 0 = the old order of draws and no abort, decision-identical to 016 — check with the `FIXED_ITERS=3000`
  `cmp` test of 016).
- Acceptance: `if (ok && newCost < limit)`.
- `totalCost(cur)` is O(routes) per insertion (≤ ~60 routes), negligible against an insertion.
- Count the aborts and report them in the `R&R:` debug line (`aborted N`).
- **Check build** `CHECK_ABORT`: when the abort condition is hit, do not stop; finish the recreate and count
  the cases where the finished iteration would have been accepted (`newCost < limit`) = wrong aborts. Report
  the wrong-abort count per test (expect ~0).
- Screening: base (`EARLY_REJECT=0`) vs `EARLY_REJECT=1` on t06, t12, t18, t24, gen/g17_urban.in,
  gen/g22_urban_many.in, seeds 81–85, `SLOW=4` and `SLOW=1`; report iterations and `python3 tools/score.py`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `ad40408` (macro `EARLY_REJECT`, default 1), reverted in `b3881f6`. No logged run.
- **Results:** `EARLY_REJECT=0` decision-identical (15/15 `cmp`). `CHECK_ABORT` (seed 1, `SLOW=1`): aborts in
  25–51% of the iterations (t06 51%, t12 25%, t18 26%, t24 29%, g17 39%, g22 28%); wrong aborts 0 except t18
  (1.8% of the aborts) and t24 (2.8%) — rural route-days switched to the cheaper urban tariff.

  Screening (`SLOW=4`, seeds 81–95): g17 −0.35% ± 0.67, g22 −0.42% ± 0.51, t18 +1.00% ± 0.87, t24 −0.47% ± 0.54.
  Confirmation (paired change ± se, iteration ratio):

| Test | `SLOW=4`, seeds 96–115 | `SLOW=1`, seeds 96–105 | Iterations |
|---|---|---|--:|
| t06 | −0.15% ± 0.06 | – | ×1.24 |
| t12 | −0.19% ± 0.29 | – | ×1.03 |
| t18 | +0.04% ± 0.48 | −0.48% ± 0.53 | ×1.08 |
| t24 | +0.10% ± 0.42 | +0.39% ± 0.41 | ×1.19 |
| g17 | −0.42% ± 0.43 | −0.08% ± 0.50 | ×1.28 |
| g22 | −0.21% ± 0.41 | −0.03% ± 0.58 | ×1.06 |

- **Verdict:** partial (more iterations, no measurable cost gain on the time-bound tests); reverted under the
  benchmark protocol (keep only if the target or time-bound tests improve).
- **Lessons:**
  - ×1.2 iterations on t24 should be worth ~−0.5% by the time curve, measured +0.1/+0.4%: the wrong aborts
    (rejecting rare tariff-switch improvements) or the changed random stream may cancel it. An exact bound
    (allow for the tariff-switch saving of the remaining urban customers) could be tried later.
  - Iterations are rejected mostly late in the recreate (t18: 26% aborts but only +8% iterations).
