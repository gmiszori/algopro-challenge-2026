# 014 – Exact speedups: flat day sequences, O(1) later-τ pass, incremental insertion update

- **Parent:** 010 (current code `9630385`: 010 behaviour with GRAN 0, REGRET_P 0, plus `SLOW` emulation)
- **Date:** 2026-11-20

## Idea

Three decision-identical speedups of ruin and recreate, each verified separately:

- **A. Flat day sequences.** Store a route's day sequences in one `vector<int>` indexed by the existing
  `offV` offsets instead of `vector<vector<int>> dayseq` (Q small vectors per route). Copying a route (the
  undo backup in `touch`) and rebuilding it then need ~40 fewer allocations.
- **B. O(1) pass 1 and propagation-based cost in the slow path** of `bestInsertImpl` (the "later τ" path): no
  more building the day sequence with c inserted (`build` lambda) and re-simulating it with `dayPass1` and
  `dayCost`.
- **C. Incremental update after an insertion** (`insertAt`): update only c's days instead of `rebuild` from
  scratch when τ does not change.

## Why

- The judge runs the big tests at ~1/4 of our speed (012), and t24 cost changes by ~2–2.5% per halving of the
  time. 012/013 showed that cheaper-but-cruder search (granular positions, smaller ruins) and costlier
  smarter recreate (regret) both lose: exact speed is the remaining lever. A 2× exact speedup would be worth
  ~2% cost on every large judge test, i.e. ~+0.06–0.07 score per large test.
- Profile of the current code on t24 (`build/sample013_t24.txt`, 3787 samples): slow path of
  `bestInsertImpl` ≈ 25% (`build` lambda 289, `dayPass1` 256, `dayCost` 317, memmove), `rebuild` after an
  insertion ≈ 21% (813), `rebuild` after the removal ≈ 4%, route copies/allocation ≈ 10% (memmove 262,
  malloc/free ~100), fast path ≈ 40%.
- Expected: B removes most of its 25%, C about 60% of its 21%, A part of the 10% → time per iteration × ~0.6.

## Expected effect

- Identical decisions: `FIXED_ITERS=3000` costs identical to the baseline on t06, t12, t18, t24 (seeds 1–3)
  after each of A, B, C.
- Iterations at `SLOW=1`: t24 ×1.5 or more, t18/t12/t06 ×1.3 or more.
- Mean cost at `SLOW=4` (fresh seeds): t24 −1% or better, no test worse than 1%; at `SLOW=1` no test worse
  than 1%.

## Implementation notes

Baseline binaries first (from the current commit): `build/v014base` (non-EVAL) and `build/fx014base`
(`-DFIXED_ITERS=3000`). Commit A, B, C separately; after each, the FIXED_ITERS identity (seeds 1–3, t06, t12,
t18, t24, and t04) must hold exactly, and the relevant `CHECK_*` build must run without abort on all 6 tests.

**A. Flat day sequences** (`refactor: flat day sequences in GRoute`)
- Replace `vector<vector<int>> dayseq` by `vector<int> dseq` with day q at `dseq[offV[q] .. offV[q+1])`
  (`offV` already exists and has exactly this meaning). Compute `offV` in `rebuild` from the counts per day
  before filling (count pass, then fill pass), not in `simulateDays`.
- Adapt every user (`dayPass1`/`dayCost` calls take pointer + length already; `fastSlot`, `lateIncrease`,
  `bestInsertImpl`, `simulateDays`, `rebuild`). A helper `const int *day(const GRoute &r, int q)` and
  `int dayLen(const GRoute &r, int q)` keeps the code readable.

**B. Slow path without re-simulation** (`perf: O(1) later-tau pass in the insertion search`)
- Math: one leg of a day maps the departure time x from a node to the departure time from the next stop v:
  `x → max(x + TT(u,v), A[v]) + V`. Every composition of such maps has the form `x → max(x + α, β)`, and
  `(α1, β1)` then `(α2, β2)` compose to `(α1 + α2, max(β1 + α2, β2))`. For a whole day starting at τ, the
  return time is `max(τ + α, β)`: `α` is the duration without waiting (`c1` in `dayPass1`, `dnw`) and `β` is
  `Eq` (`c2`). Use NEG for "no β" (identity: `(0, NEG)`; NEG + α must not overflow: NEG = LLONG_MIN / 4 is
  fine).
- In `simulateDays`, per day and slot j = 0..L (flat index `offS[q] + j`), store
  - `preA/preB[j]`: the map from τ to the departure time from stop j − 1 (j = 0: identity);
  - `sufA/sufB[j]`: the map from the arrival time at stop j (j = L: at the depot) to the return time:
    serve stop j (`α = V, β = A + V`), then the legs to the following stops, then the travel to the depot
    (travel only: `α = TT, β = NEG`); j = L: identity.
  These do not depend on τ.
- New day with c inserted at slot k (prev = stop k − 1 or depot, next = stop k or depot):
  `pre[k]` ∘ travel(prev → c) (`TT, NEG`) ∘ serve(c) (`V, A[c] + V`) ∘ travel(c → next) (`TT, NEG`) ∘ `suf[k]`
  → `(α, β)`; `Eq_new = β`. Feasibility (capacity, `α ≤ M`) is already established by `fastSlot` for every
  slot that reaches the slow path (FAST_OK or FAST_LATER_TAU), so the slow path needs only `β`:
  `tau = max(tauRest, max over c's days of tauLow(β))`. Remove `slotState/slotE` and the `build` + `dayPass1`
  calls there.
- Cost of day q at the new τ' > τ (replaces `build` + `dayCost`): propagate from τ' through the prefix stops
  j < k, comparing the new service start `max(arr, A)` with `r.st` (at τ); accumulate the lateness change.
  If a stop's start is unchanged, everything after it equals the τ schedule with c inserted, so the day cost
  is exactly `fastCost[idx]` (already computed). Otherwise continue: c's start and lateness from the new
  departure of stop k − 1 (or τ' if k = 0), then the stops j ≥ k, comparing with `r.st` (the old schedule
  without c) until a start is unchanged (as in `fastSlot`). Lateness = `r.dpen[q]` + prefix change + c's
  lateness + suffix change; distance and tariff as in `fastSlot`. Keep the slot cache by τ
  (`slotTau/slotCost`).
- `CHECK_FAST` (extend it): for every slow-path day, also compute the old way (`build` + `dayPass1` +
  `dayCost`) and `abort()` if `β != Eq` or the cost differs (relative 1e-9).

**C. Incremental insertion update** (`perf: incremental route update after an insertion`)
- `insertAt(c, ri, pos)` today: insert into `seq`, then `rebuild`. New: for each day q of c, the slot
  `k_q` = number of customers before `pos` active on q (one pass over `seq[0..pos)` with a day counter, or
  take it from the insertion search). Compute each changed day's new `Eq` from the B maps of the old route
  (O(1) per day) — or with `dayPass1` on the new day sequence. New τ = `max(T, max_q tauLow(Eq[q]))` over
  all days.
- Build the new flat arrays: for the days of c, insert c into the day sequence and simulate that day (the
  per-day body of `simulateDays`, factor it out as `simulateDay(r, q)`); for the other days copy the old
  per-stop/per-slot segments (memcpy) to their shifted offsets. If τ changed, simulate every day instead.
  Recompute `total`.
- Keep `rebuild` for everything else (removal, new routes, construction).
- `CHECK_REBUILD`: after each incremental update, compare with a full `rebuild` of a copy: every array
  element, `tau`, `Eq`, `dcost` exactly (doubles relative 1e-9); abort on mismatch.

**Evaluation**
1. Report the FIXED_ITERS identity costs after A, B and C, the CHECK runs, and the time of a
   `-DFIXED_ITERS=15000` run on t24 and `-DFIXED_ITERS=30000` on t18 (baseline vs final, 2 runs each, user
   time).
2. Mean iterations per test, baseline vs final, at `SLOW=1` (from the deciding run).
3. **Deciding run** (no selection run needed: one config): `tools/compare.sh "build/v014base build/v014"` on
   t06, t12, t18, t24, fresh seeds 16–25, at `SLOW=4` and at `SLOW=1`; `python3 build/score.py`. Keep if no
   test's mean cost is more than 1% worse in either regime (the decisions are identical, so this is only a
   guard against a speed regression).
4. If kept: commit, `tools/run_all.sh 014` (parallel), commit results/log.csv, push. If a part turns out
   slower, report it and revert only that part. Never commit `task/` or `.env`.
5. Report a short profile of the final code on t24 (`sample`, needs the sandbox disabled), top functions.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** A `1899ec5`, B `aac5224`, C `cc00b69`, log `d2aa11e`.
- **Results:** logged run of `cc00b69`:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.52 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,374,223.18 | 0.9775 | 0.933940 | 8.68 |
| t12 | 25,629,538.81 | 0.9520 | 0.862873 | 8.68 |
| t18 | 72,102,342.89 | 0.9750 | 0.926868 | 8.68 |
| t24 | 212,905,735.13 | 0.9864 | 0.959612 | 8.69 |

  Sum 4.6524. Exactness: after each of A, B, C the stdout of all `FIXED_ITERS=3000` runs (t04–t24, seeds 1–3) is
  byte-identical to the baseline; `CHECK_FAST` (O(1) Eq vs `dayPass1`, later-τ cost vs `build` + `dayCost`),
  `CHECK_PRUNE`, `CHECK_REBUILD` (every array vs a full rebuild): no abort on all 6 tests.

  FIXED_ITERS user time, baseline → final: t24 (15k) 5.33 → 4.02 s (×0.75; B 5.45 → 4.43, C → 4.04), t18 (30k)
  ×0.86, t12 ×0.91, t06 ×0.985. Iterations (deciding run, `SLOW=1`): t06 ×0.99, t12 ×1.09, t18 ×1.13, t24 ×1.29.

  Deciding run, seeds 16–25, base → 014: `SLOW=4` t06 +0.03%, t12 +0.81%, t18 −1.44%, t24 −0.22% (sum 3.474 →
  3.495); `SLOW=1` t06 0.00%, t12 +0.49%, t18 −0.69%, t24 −0.17% (sum 3.619 → 3.629).

  Profile after 014 (t24): `bestInsertImpl` (fast path, inlined) 59%, `simulateDay` 12%, memmove (route copies
  in `touch`/undo) 10%; `dayPass1`/`dayCost`/`build` in the slow path are gone, `rebuild` 606 → 86 samples.

  **Confirmation for submission** (main chat; 014 + search end 9.5 s, commit `b2739b7`, vs the submitted 007,
  fresh seeds 36–45, t18/t24 also 46–55): `SLOW=4` t06 +0.01%, t12 −0.1%, t18 −0.4% (20 seeds), t24 −1.15%
  (20 seeds); `SLOW=1` t06 +0.05%, t12 −0.2%, t18 +0.2%, t24 −1.2%, sum 3.616 → 3.646. Submitted: judge
  **90.68** (007: 89.16).

- **Verdict:** worked (exact; ×1.29 iterations on t24, ×1.13 on t18), smaller than predicted (×1.5).
- **Lessons:**
  - The (α, β) composition makes the later-τ check O(1) and removes all re-simulation from the insertion
    search; the fast path itself (≈ 60%) is now the bulk of the time.
  - Decision-identical speedups show up only on t24 in cost (−0.2% alone, −1.2% together with 010 and the
    longer search); t06/t12 are not iteration-bound at all.
