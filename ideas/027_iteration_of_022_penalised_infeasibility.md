# 027 – Search through infeasible space: penalised duration and capacity

- **Parent:** 022
- **Date:** 2026-11-20

## Idea

The recreate may insert a customer into positions that violate the route duration M or the capacity C. Such a
position costs its normal cost plus `λM · (duration excess) + λC · (load excess)`, summed over the days. The
SA works on this penalised cost. Every 100 iterations λM and λC adapt so that about 20% of the accepted
solutions violate the respective constraint. The best **feasible** solution is tracked separately and is the
only one ever output. Only M and C become soft; τ ≥ T and the route count K stay hard.

## Why

- The constraint-bound types are our weakest on the judge (tests 20/21/22, local t18): K-limited instances use
  7–13 routes that all run every day (016), the many-window type has 41% duration-bound car-days with 4.5 h of
  waiting (017).
- Hard constraints cut the search space into regions that the R&R can only cross through feasible states.
  A customer swap between two full routes needs an intermediate state where one of them is over the limit.
  HGS (Vidal) gets much of its strength from penalised violations with adaptive penalties.
- The R&R loop itself is tuned out (018, 019, 023, 024): this changes which states the loop may visit, not
  how it picks customers.
- Counter-evidence (after 012): ≤ 0.8% of the reinsertions were *completely blocked* on t06/t12/t18, ~4% on
  t24. That counts customers that fit nowhere, not the cheaper positions excluded by the limits, so it does
  not settle the question.

## Expected effect

−1–2% at `SLOW=4` on the constraint-bound types (g20, g21, g22, t18); t24 and t12 not worse (|t| < 2). If the
infeasible share is held near 20%, the best feasible solution must still improve throughout the run (no long
stretch with no feasible acceptance).

## Implementation notes

All of it behind a macro `PENALTY` (default 0). With `PENALTY=0` the decisions must be identical (`cmp` of the
`-DFIXED_ITERS=3000` stdout on t04, t06, t12, t18, t24, `SEED` 1–3).

**Exact excess definitions (per route, per day q with stops):**
- Duration: the route's τ stays `max(T, max_q tauLow(Eq_q))` (unchanged rule). At that τ every waiting-induced
  overrun is removed, because `β_q = Eq_q ≤ τ + M`, so the return time is `max(τ + α_q, β_q)` and the
  duration is `α_q` whenever `α_q > M`. α_q is the no-wait duration `dnw[q]` (time-map α of the whole day).
  So **excM_q = max(0, dnw[q] − M)**, independent of τ, exact. (A τ earlier than the rule could trade
  lateness for duration excess; we do not search that.)
- Capacity: **excC_q = max(0, maxLoad_q − C)**, where maxLoad_q = max(departure load, load after each stop) =
  `preMax[offS[q] + L]` after `simulateDay`.
- Penalised day value: dcost[q] stays the **pure** cost (fees + km + lateness). Per route store
  `excM[q]`, `excC[q]` (set in `simulateDay`) and the sums `sumExcM`, `sumExcC` (set wherever `total` is
  summed: `simulateDays` and the incremental branch of `insertCustomer`). The penalised route value is
  `total + λM · sumExcM + λC · sumExcC`, computed on the fly (λ changes, stored values do not).

**Where infeasibility is decided today, and the soft version:**
1. `dayPass1` returns false on load > C or c1 (= no-wait duration) > M. Add a soft mode (template bool or
   a flag) in which these checks are skipped and Eq is still returned. `rebuild` uses the soft mode when
   `PENALTY` is on. `routeCost` / `solutionCost` (final report, split start) stay hard.
2. `fastSlot`: the three capacity tests and the dnw test return `FAST_INFEASIBLE`. In soft mode compute
   instead, in O(1):
   - new max load = `max(preMax[b+k] + e, loadBefore_k + f, sufMax[b+k] + f)` with
     `loadBefore_k = k == 0 ? load0[q] : loadAfter[v+k-1]` → `newExcC = max(0, newMaxLoad − C)`;
   - new dnw = `dnw[q] + TT(prev,c) + V + TT(c,next) − (L == 0 ? 0 : TT(prev,next))` →
     `newExcM = max(0, newDnw − M)`;
   - return them through two extra out-parameters (cache them per slot like `fastCost`), and never return
     `FAST_INFEASIBLE` for these reasons. If `newDnw > M`, `ret − τ > M` at every τ, so the slot takes the slow
     path (`FAST_LATER_TAU`), which computes τ from `slotEq` exactly as today; the excess above is exact at
     that τ.
3. `bestInsertImpl`: per evaluated day k add `pk = λM · (newExcM − excM[q]) + λC · (newExcC − excC[q])` to
   both `total` and `run` (fast and slow path). Both increments are ≥ 0 (insertion never shortens dnw by the
   triangle inequality, never lowers a load), so every lower bound (`lbAbs`, `sumLB`, `run`) stays valid
   without change. The returned delta is penalised; callers (`reinsert`, `construct`) compare penalised
   deltas. A new singleton route (`openRoute` candidate) is compared with its penalised value too.
4. Removal in the ruin calls `rebuild` (soft): excesses can only fall.

**Search loop (`ruinAndRecreate`):**
- `curCost` = Σ penalised route values. After a λ change, recompute `curCost` from the routes (O(routes)).
- Acceptance unchanged (SA on penalised cost). After an accepted move: if `Σ sumExcM == 0 && Σ sumExcC == 0`
  and the pure cost < `bestFeasCost` → save `bestOut` (only feasible solutions are ever saved). The start
  (feasible) initialises `bestOut`/`bestFeasCost`.
- λ start values (scaled by instance quantities, never per test): `λM0 = P0 · v`, where v = median over i of
  `D(0,i) / TT(0,i)` (cost of one second of rural driving; the units of excM are seconds); `λC0 = S0 / C`
  (fee per unit of capacity). Every 100 iterations: `fM` = share of the accepted solutions in that window with
  `Σ sumExcM > 0` (same for C); `λ *= 1.2` if f > 0.25, `λ *= 0.85` if f < 0.15. Clamp λ to
  `[λ0 / 100, λ0 · 1000]`. A window without acceptances leaves λ unchanged.
- Stats on stderr (non-EVAL): final λM/λC, share of infeasible accepted solutions, number of feasible-best
  updates, iteration of the last feasible-best update.

**Verification (`CHECK_PENALTY` build):**
- After every `simulateDays` / incremental `insertCustomer`, recompute each day's dnw and max load from the
  day sequence directly (a plain loop) and compare excM/excC/sums (abort on mismatch). Extend the existing
  `CHECK_FAST` reference: for every slot evaluated in `bestInsertImpl`, build the day with c inserted and
  compare the penalised day value (pure cost via `dayCost` at the chosen τ plus the directly computed
  excesses) with the fast/slow result.
- The final output must pass `build/checker` (feasible) on every test with `PENALTY=1`.
- Run `CHECK_PENALTY` + `CHECK_FAST` + `CHECK_REBUILD` with `PENALTY=1`, `FIXED_ITERS=1000` on t06, t12, t18,
  t24, g22: no abort.

**Screening** (`SLOW=4`, 15 fresh seeds from 206 on): g20, g21, g22, t18, t24 (+ t12), paired vs
`PENALTY=0`. Report also the stderr stats above.

Risks: the SA may spend too long in the infeasible region (bestFeas updates stop); the λ schedule needs the
20% target to hold. Long overloaded routes make removal-and-reinsertion moves cheap in penalised terms, which
could drift; the clamp keeps λ from vanishing.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `a1dba6b` (027 = `PENALTY=1 PENALTY_CAP=1`), reverted in `a51c138`. Before: working-tree change on `8bec36d`; the
  027 state of the code. Default `PENALTY=0` decision-identical
  (15/15 `cmp`, `FIXED_ITERS=3000`, t04–t24 seeds 1–3). `CHECK_PENALTY` + `CHECK_FAST` + `CHECK_REBUILD`,
  `PENALTY=1`, `FIXED_ITERS=1000`: no abort on t06, t12, t18, t24, g21, g22; all outputs feasible.
- **Results:** screening `SLOW=4`, seeds 206–220, `PENALTY=1` vs `PENALTY=0` (paired change ± se, t,
  iteration ratio):

| Test | Mean `PENALTY=0` | Mean `PENALTY=1` | Change | t | Iters |
|------|------:|------:|------:|---:|---:|
| g20 | 53.84M | 53.89M | +0.10 ± 0.24% | +0.4 | ×0.99 |
| g21 | 163.15M | 163.60M | +0.28 ± 0.30% | +0.9 | ×0.92 |
| g22 | 78.49M | 78.95M | +0.61 ± 0.68% | +0.9 | ×0.96 |
| t12 | 25.54M | 25.54M | +0.02 ± 0.46% | +0.0 | ×0.95 |
| t18 | 72.40M | 71.87M | **−0.72 ± 0.30%** | −2.4 | ×0.92 |
| t24 | 222.21M | 330.79M | **+48.99 ± 18.46%** | +2.7 | ×0.79 |

  t24: 5 of 15 seeds never became feasible again after the first accepted moves (output = the 547M start).
  In the 1000-iteration CHECK run of t24, 100% of the accepted states had a capacity excess and 72% a
  duration excess; λC grew only ×1.2 per 100 iterations. The other 10 t24 seeds were neutral (−2.0 … +3.0%).
- **Verdict:** failed (t24 catastrophic; the t18 gain did not survive the iteration 029).
- **Lessons:** an adaptive penalty must guarantee the way back to feasibility (a hard escalation), or the
  run can end with only its start as the best feasible solution. Capacity excesses on t24 are easy to create
  and hard to repair by R&R moves.
