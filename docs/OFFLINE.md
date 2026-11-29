# Offline guide (final, 2026-12-05)

The final is offline: no AI and no internet, only this repository and our own knowledge. This guide explains
the solver so that a person can read, run, change and check it alone. `CONCEPT.md` has the full record (problem
summary, judge limits, every idea with its numbers and the lessons); `task/utvonal.hu.pdf` is the authoritative
statement.

Contents: 1 the problem in short · 2 the solver pipeline · 3 data structures · 4 the hot path: insertion ·
5 the search · 6 build, run, check · 7 changing the code safely · 8 lessons that save time · 9 if the task changes.

## 1. The problem in short

- A depot (0) and N customers, asymmetric distance `d` (m) and time `t` (s), both with the triangle inequality.
  Q days; on day q customer i needs `e` units delivered and `f` units picked up (or nothing that day).
- At most K routes. A route = departure time τ ≥ T and a customer sequence, **the same on every day**; on a day
  the customers without demand are skipped, a route with nobody left does not run.
- Hard, every day: return ≤ τ + M (waiting included), load ≤ C at departure and after every stop. Service starts
  at `max(arrival, a_i)` and takes V; a start after `b_i` costs `w_i` per second.
- Cost of a day = Σ over running routes of `S_k + P_k · max(0, D − Dfree_k)` + lateness, k = 1 (urban tariff) if
  the route visits an urban customer that day. Score = min(1, (G/X)³).
- What matters in practice: the fixed fee per running car-day dominates, so consolidation (few cars a day) is the
  main lever; distance above the free allowance comes second; lateness ends up near zero.

## 2. The solver pipeline (`src/utvonal.cpp`, one file, C++20, standard library)

`main` → `readInput` → `solve` → output (the best of `solve` and plain singleton routes, if those are feasible).

1. **Input** (`readInput`, `renumber`): fast stdin parser; one interleaved matrix `mat` of `{d, t}`; the
   customers are renumbered along a nearest-neighbour tour so that the matrix reads of a route fall near the
   diagonal (cache, idea 067); `origId` maps back for the output.
2. **Starts** (`solve`):
   - K < N: `splitStarts` — giant tours (nearest neighbour + 2-opt, angle sweeps) cut into routes by an exact DP
     (`splitTour`), until `SPLIT_END` 0.5 s.
   - Cheapest insertion (`construct`) in three fixed orders (farthest first, by window start, by window end) and
     then noisy farthest-first orders, until `CONSTRUCT_END` 0.15 s. A new route is opened only when cheaper.
   - The cheapest start wins. If no start fits K routes: an uncapped start that the search squeezes down to K
     (`sqActive`, idea 156).
3. **Search** (`ruinAndRecreate`, until `SEARCH_END` 9.9 s): N ≤ 700: three runs of a third of the time each
   from the same start, best kept, then a set partition (`spSolve`) over the routes of their new bests in the
   last `SP_T` seconds. 700 < N ≤ 1000: two runs. Larger: one run.
4. **Output**: `R`, then per route `τ m c1 … cm` with the original customer ids.

## 3. Data structures

Instance (globals, after renumbering):

| Name | Meaning |
|---|---|
| `mat[i * n1 + j]` | `{d, t}` of the arc i → j (`D(i,j)`, `TT(i,j)`), n1 = N + 1 |
| `efm[q * n1 + i]` | `{e, f}` of customer i on day q (short) |
| `cust[i]` | `{a, b, w, r}`: window, lateness price, tariff (0 rural, 1 urban) |
| `activeMask[i]`, `daysOf[i]` | the days with demand, as a bitmask and as a list |
| `dayBytes[i]` | the same days as 48 bytes (vector type); running sums of these give the position of a customer's slot on each day without a loop |
| `maxX[q]` | the largest max(e, f) of any customer on day q (for the cheap capacity test) |
| `nbr[i]`, `nbrC[i]` | the 40 / 100 nearest customers by d(i,j) + d(j,i) |

Route state `GRoute` (one per route, in `cur`):

- `seq`: the sequence; `tau`: the departure time (one for all days).
- Per day q, `dy[q]` (`Day`): where the day's sub-sequence sits in the flat arrays (`off`, `cap`), its length
  `len`, departure load `load0`, distance `ddist`, lateness `dpen`, urban flag, return time `ret`, the no-wait
  duration `dnw` (a lower bound of the duration at any τ) and `mx` (a load bound). `dcost[q]` = the day's cost.
- `dseq`: all days' sub-sequences in one array with spare room per day, so an insertion only touches the
  inserted customer's days (idea 045).
- `ps[]` (`PS` per stop): `cw` = waiting summed up to the stop, `key` = cw + the stop's slack to its deadline,
  `w`, service start `st`. With these, a delay of x at a stop is absorbed in closed form: stop i is delayed by
  max(0, x − cw_i) and costs w_i · max(0, x − key_i) (idea 098).
- `loadAfter`, `preMax`, `sufMax`: the load arrays, kept only on days where the capacity can bind (`capFree`).

Exact departure time: for a fixed sequence τ = max(T, max_q(E_q − M)), E_q = earliest return on day q (no
lateness trade-off is needed because waiting only grows with τ). With c inserted: max(τ, ret' − M).

Updates without a new simulation: `insertCustomer` / `insertDay`, `removeMarked` / `removeDay`, `shiftDay` /
`retimeDays` (τ changes). `rebuild` is the slow exact recomputation from `seq`. Undo: `touch(ri)` backs up the
sequence and τ of every route a move changes; a rejected move rebuilds just those routes (`undoMove`).

## 4. The hot path: insertion (~80% of the run)

`bestInsertInRoute(r, c, bound, …)` → `bestInsertImpl<false>`: the cheapest position of customer c in route r,
or nothing if no position beats `bound` (the best found in other routes so far).

- `callExcluded`: before any scan, the sum over c's active days of each day's cheapest slot (no delay
  propagation) is a lower bound; if it reaches `bound`, the whole call returns (excludes about half the calls).
- Per position and active day `fastSlot`: O(1) capacity and duration tests, then the cost at the current τ with
  the delay propagated through the following stops until waiting absorbs it. `FAST_LATER_TAU` means τ must
  move: `laterSlotCost` prices the day at the later τ.
- Pruning: the days not yet evaluated count with their lower bounds, so a position stops as soon as its partial
  sum cannot win. The scan starts at the neighbour's position (`hint`), the old route of a removed customer is
  tried first, from its old position.
- The insertion key is the exact cost change plus a price of the added time on days where the distance is still
  free (`timePrice`, `SLACK_*`, ideas 055, 219): it steers towards compact days.
- `bestInsertImpl<true>` is the unpruned reference used by the `CHECK_PRUNE` build.

## 5. The search (`ruinAndRecreate`)

One iteration:
1. **Ruin** (`ruin`): k = 1 … `ruinLimit()` customers (85, or 0.36 N clamped to [40, 85] for N ≥ 100). 20%
   related (a seed and its nearest neighbours), 55% strings (around the seed in up to 2 routes), 25% a whole
   route (≤ 40 customers). Seeds and routes are picked by route cost with probability 0.8.
2. **Recreate**: the removed customers in random order or most active days first; each goes to the cheapest
   position over the candidate routes (`candRoutes`: the routes of its 40 nearest neighbours, at most 20, plus
   one random route of neighbours 40–100, plus its old route), or a new route while fewer than K run.
3. **Accept** (threshold accepting): new cost < current + 2 · temp. The threshold is known before the recreate,
   so the recreate stops as soon as partial cost + a lower bound of the rest reaches it (idea 130). temp starts
   at 18 · cost / N and falls geometrically to 10⁻³ of that.

Around it, checked every 16 iterations: fleet minimisation once at 40% of a run (`fleetMin`: K ≥ N: the 3
routes with the lowest load relative to their tariff class are each removed and repaired, the cheapest repair is
kept; K < N: the smallest route; then a 1.5 s trial with the fleet capped, undone unless a new best appears);
stall reset to the best after 20% of the run without a new best; the squeeze (one route removal
per 2% of the run until K is reached). The best solution is kept as `bestOut`.

Set partition (`spAdd`, `spDfs`, `spSolve`, N ≤ 700): the routes of new bests after 30% of each run go into a
pool; at the end a depth-first search with a Lagrangian bound picks the cheapest exact cover of the customers.

## 6. Build, run, check

```bash
tools/run_all.sh                 # judge flags, all task/t*.in, 10 s each, checker, appends results/log.csv
build/checker task/t06_budapest.in out/t06_budapest.out   # constraints, cost breakdown, score
g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal src/utvonal.cpp -lm   # exactly the judge build
g++ -std=c++20 -O2 -o build/dbg src/utvonal.cpp           # debug build: progress on stderr, reads SEED
SEED=3 build/dbg < task/t12_budapest.in > /tmp/o.out      # one seeded run
```

On macOS use Homebrew `g++-16` (Apple's g++ lacks `bits/stdc++.h`) and drop `-static -s`.

Comparing versions (single runs vary by ±3% on the big tests, so always compare seed means):

- `tools/compare.sh "build/a build/b" "t12_budapest t24_kecskemet" "1 2 3 4 5" 4 > cmp.txt` then
  `python3 tools/score.py cmp.txt --ref build/a`: per-test means, paired change with its standard error and t.
  |t| ≥ 2 is a signal, below is noise.
- **Fixed-work mode** (non-EVAL builds): with `WORK_RATE`, `WORK_T0` (and `WORK_W`) set, the clock counts work
  instead of seconds, so a run depends only on (binary, instance, seed) and many can run in parallel without
  disturbing each other. `tools/fw_run.sh BIN INSTANCE SEED` uses the judge-level rates in
  `tools/fw_calib_179.txt`. **The rates are machine-specific**: on another machine, time a few runs and refit
  them with `tools/fw_fit.py`, or simply compare in wall-clock mode with one run per core.
- **Exactness check for a refactoring or a speed-up**: build with `-DFIXED_ITERS=8000` (a fixed iteration count,
  no clock) before and after, run both on many instances with the same seeds, and compare the outputs with
  `md5sum`; they must be byte-identical. Also build with `-DCHECK_REBUILD`, `-DCHECK_FAST`, `-DCHECK_PRUNE` (the
  fast paths are compared with the slow exact ones; a mismatch prints `CHECK_…` on stderr) and with
  `-fsanitize=address,undefined`.
- Robustness: `tools/fuzz.sh 40 SEED 4` (random instances over all size groups, judge build, wall clock) and
  `tools/fuzz_border.sh 4 SEED 4` (the group borders). Any invalid output, crash or overrun is 0 points.
- Instances: `tools/gen.py` (see its `--help`) and `tools/gen_suite*.sh` make test suites; G = 1 there, so
  compare costs, not scores. `task/megjelenito.py` is the organisers' visualiser.

Debug output (stderr, non-EVAL): the starts, `trace FRAC best cur routes` 20 times per run, fleet minimisation
and squeeze events, the final `routes= cost= G/X= score= time=` and the work counters.

## 7. Changing the code safely

- Every tunable is a `#define` with `#ifndef` at the top, so a variant is a `-DNAME=value` build, no edit.
- The source limit is 100 KB and the file is at about 99.8 KB: remove comments before adding code.
- `SEARCH_END` 9.9 s is set for the online judge (10 s limit; it measured 9.901–9.906 s). On another machine or
  limit, measure the real time of the judge build first (`/usr/bin/time`), the largest instance with several
  copies at once, and lower it if needed. A timeout is 0 points.
- `EVAL` builds ignore `SEED`; build without `EVAL` for comparisons, otherwise every "seed" is the same run.
- The output must stay valid even in the worst case: `main` falls back to singletons if nothing feasible was
  found. Keep that path.
- Keep the random stream in mind: an extra `urand()` changes every later decision (one unused draw in `ruin` is
  kept on purpose for that reason).

## 8. Lessons that save time

- The basin (which customers share a route) is fixed in the first 20–25% of the search; most of the rest is
  polishing. Bad runs pay for extra car-days.
- More compute helps only the big instances: 2× ≈ −0.4% cost, 4× ≈ −0.65%. Small instances (N ≤ ~200) are
  converged in a second. Exact speed-ups were the main source of late gains.
- Knobs are on a plateau: the best of many variants on the same seeds shrinks to zero on fresh seeds. Decide on
  a second, fresh-seed stage, never on the first screen.
- Things that failed many times (do not retry without new evidence): parallel threads (one core), soft
  constraints, crossover/populations, regret or granular insertion, adaptive ruin weights, time-window or day
  relatedness, ruin-size schedules, classical 2-opt/Or-opt polish (the R&R optima are already local optima),
  late acceptance / record-to-record (threshold accepting won), early aborts by estimate.
- Things that worked: cheapest insertion by the real per-day cost; ruin and recreate with a hot threshold
  acceptance; seeds by route cost and a string-heavy ruin mix; a DP split start when K binds; one fleet
  minimisation with a trial; renumbering for cache locality; exact bounds that skip whole insertion calls;
  closed-form updates; several shorter runs plus a set partition for N ≤ 700.
- Judge draws vary by ±1 point in total; compare by local seed means.

## 9. If the final task differs

Map the change to the code before writing anything:

| Change | Where |
|---|---|
| Different cost terms or tariffs | `setDayCost`, `dayCost`, `fastSlot` (`base`, `extra`), `laterSlotCost`, checker |
| Routes may differ per day | the whole `GRoute` model assumes one sequence for all days; a per-day solver is simpler (each day alone) |
| New hard constraint per stop | `dayPass1` / `simulateDay` (exact), `fastSlot` (fast test), then `CHECK_FAST` |
| Different τ rule | `tauLow`, `rebuild`, the τ logic of `bestInsertImpl` / `laterSlotCost` |
| Time limit | `SEARCH_END`, `CONSTRUCT_END`, `SPLIT_END`, `SP_T` |
| Input / output format | `readInput`, the end of `main`, `tools/checker.cpp` |

Always extend `tools/checker.cpp` first, so every output can be verified independently of the solver.
