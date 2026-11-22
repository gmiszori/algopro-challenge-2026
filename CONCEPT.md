# AlgoPro Challenge 2026 – `utvonal` (route planning)

Solo entry for the AlgoPro Challenge 2026 (https://challenge.algopro.hu). Live preliminary leaderboard:
https://ranking.cms.algopro.hu/. Questions to the organisers: "Kommunikáció" menu in the judge system.
Online round: 2026-11-20 12:00 – 2026-11-29 24:00. Final (top 10): 2026-12-05, Budapest, **offline, no AI, no
internet** – only our earlier solutions and own knowledge. Keep the code and these notes understandable without AI.

> The authoritative statement is the Hungarian PDF `task/utvonal.hu.pdf`. The summary below is a translation;
> if anything seems off, check the PDF.
>
> **Correction by the organisers (2026-11-20 14:42):** the statement wrongly said that P₀ and P₁ are 32-bit
> floats. Correct: they are real numbers with at most 3 decimals. The judge reads the tariffs as 64-bit
> `double` and computes the whole cost in double without intermediate rounding; `megjelenito.py` does the
> same. The corrected statement from the judge system has replaced `task/utvonal.hu.pdf` in the working tree
> (not yet committed, 2026-11-21). Nothing else changed: tests and scoring are the same.

## 1. Problem summary

A depot (id 0, at the origin) and N customers (1..N). Asymmetric distance `d[i][j]` (m) and travel time `t[i][j]`
(s) for every pair, both satisfying the triangle inequality. Coordinates `(x, y)` are informational only.

We must serve Q days. On day q customer i needs `e[q][i]` units delivered from the depot and `f[q][i]` units
picked up and brought back. A customer not listed on a day has no demand that day. Every customer appears on at
least one day.

**Customer data (same every day):** time window `[a_i, b_i]`, priority `w_i`, tariff category `r_i`
(0 = rural/vidéki, 1 = urban/városi; urban = same county as the depot, Budapest + Pest counted as one).

**Solution:** at most K routes. Each route = integer departure time τ ≥ T and a sequence of customers. Every
customer is on exactly one route. **The routes are the same on every day.** On day q, customers with no demand
are skipped (the order of the others is kept); a route with no remaining customer does not run that day.

**Running a route on a day:**
1. Leaves the depot at τ loaded with Σ e of that day's remaining customers.
2. Visits them in order. Arrival ρ → service starts at `s_i = max(ρ, a_i)` (waits if early). Unload e, load f;
   service takes V seconds, then departs.
3. Returns to the depot.

**Hard constraints (every day, every running route), violation → 0 points for the test:**
- τ ≥ T,
- return to the depot ≤ τ + M (waiting included),
- load ≤ C at departure and after each customer.

**Cost of a day** = Σ over running routes of `S_k + P_k · max(0, D − D_k)` + Σ late penalties `w_i · (s_i − b_i)`
for `s_i > b_i`. `D` = total distance of that route that day (depot→…→depot). `k` = 1 (urban tariff) if the route
visits at least one urban customer that day, else 0. `P_k` is a real number with at most 3 decimals, read
and used as `double` (see the correction above).
Total cost X = sum over all days. **Score per test = min(1, (G/X)^3)**, G = target cost in the input (+10% over
G ≈ 75%, +20% ≈ 58%).

**Input:** `N Q K C M V T` / `S0 D0 P0` / `S1 D1 P1` / `G` / N lines `r a b w x y` / (N+1)×(N+1) `d` matrix /
(N+1)×(N+1) `t` matrix / Q blocks: `L` then L lines `i e f` (ascending i, e+f > 0).

**Output:** `R` (1 ≤ R ≤ K), then R lines: `τ m c_1 … c_m`.

**Guarantees:** a feasible solution exists. Most tests have K = N and `t0i + V + ti0 ≤ M` for all i (so singleton
routes with τ = max(T, a_i − t0i) are feasible). The others have K = max(⌊N/40⌋, 10).

## 2. Judge / limits

- Single source file, ≤ 100 KB, standard library only. Language: **C++20**.
- Compile: `g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm`
- **Time limit 10 s per test, memory 1 GiB.** The search stops at 10.0 s (`SEARCH_END`, user's decision
  2026-11-21, `9af89f4`; judge times 9.987–9.994 s, a margin of only 6–13 ms. Before: 9.95 s, judge times
  9.936–9.944 s. `671e2b9` had tried 10.0 s once and gone back to 9.95 s for the margin).
- **The judge gives us one core** (030): no parallel workers.
- Unlimited submissions, ≥ 2 minutes apart. Leaderboard = 25 preliminary tests (best submission). Qualification
  = **last submission** re-run on a different but similar hidden test set (5 groups × 20 points, N ranges
  25–50, 100–200, 400–600, 800–1000, 1200–1500). → Do not overfit to the 5 local tests.

## 3. Local data and observations

Local tests: `task/t00_pelda.in` (example, with `.out`), `t04`, `t06`, `t12`, `t18`, `t24` (numbers = preliminary
test ids). Preliminary test table: see the PDF page 5.

| Test | N | Q | K | urban/N | visits/day | deliver/day | pickup/day | G/Q |
|------|--:|--:|--:|--:|--:|--:|--:|--:|
| t04 Békéscsaba | 25 | 21 | N | 14/25 | 2 | 7 | 56 | 120k |
| t06 Budapest | 138 | 26 | N | 65/138 | 48 | 813 | 493 | 1.29M |
| t12 Budapest | 467 | 27 | 11 | 402/467 | 54 | 851 | 459 | 0.90M |
| t18 Budapest | 911 | 31 | 22 | 173/911 | 114 | 1206 | 420 | 2.27M |
| t24 Kecskemét | 1263 | 39 | N | 76/1263 | 504 | 7409 | 1416 | 5.38M |

Common parameters in all local tests: C = 1000, M = 46800 (13 h), V = 300, T = 9000 (2:30).
S0 ≈ 100000, D0 ≈ 215–274 km, P0 ≈ 0.36–0.43 /m; S1 ≈ 44–53k, D1 ≈ 87–106 km, P1 ≈ 0.45–0.49 /m.
Time windows are 3–6 h wide with only 3–26 distinct windows per test; w ∈ [3, 155].

Takeaways:
- **The fixed cost per running car per day dominates.** Main lever: few cars running per day (consolidation).
  Distance beyond the free allowance and lateness are secondary but not negligible.
- Singleton routes are hopeless (t24: ~504 cars/day vs ~50–60 implied by G).
- Capacity (delivery load at departure, and the pickup build-up) is likely binding on big tests (t24: ~7400
  units/day with C = 1000 → ≥ 8 cars/day on deliveries alone).
- A route runs on a day if *any* of its customers is active → grouping customers whose active days overlap
  matters; routes must be feasible on the worst day.

## 4. Architecture

```
CLAUDE.md          session instructions (points here)
CONCEPT.md         this file
ideas/NNN_*.md     one idea per file (immutable except Evaluation), template: ideas/TEMPLATE.md
src/utvonal.cpp    the single-file submission (reads stdin, writes stdout)
tools/             local checker/scorer, run_all script, test generator
results/log.csv    one line per evaluated run (commit, test, cost, G/X, score, time)
task/              original materials, never modified
```

Conventions in `src/utvonal.cpp`: `#ifdef EVAL` = judge build (no debug output); locally debug info goes to
stderr. A global timer stops the search at 9.95 s. Non-EVAL builds: `FIXED_ITERS=n` (deterministic run of n
iterations, for exactness checks), `INIT=FILE` (warm start), `-D` overrides of the parameters below.

### The solver (`src/utvonal.cpp`, ~1700 lines, `8f09f60`)

Pipeline of `solve()`:
1. **Input and instance** (`readInput`): one interleaved d/t matrix `mat` (015), per customer `daysOf[i]` and
   the bitmask `activeMask[i]` of its active days.
2. **Construction** (`construct`, until `CONSTRUCT_END` = 0.15 s, 011/044): multi-start cheapest insertion
   in noisy farthest-first orders; a new route is opened only when that is cheaper (002). **If K < N**: also
   giant tours (nearest neighbour + 2-opt, angle sweeps) cut by the exact DP split `splitTour` (021/022);
   the cheapest start wins. Fallback: singletons.
3. **Ruin and recreate + simulated annealing** (`ruinAndRecreate`, until 9.95 s, 003):
   - ruin (`ruin`): 1..min(N, `RUIN_MAX` = 40) customers, uniform; 40% related (seed + `NBR` = 40 nearest by
     d[i][j] + d[j][i]), 25% strings in up to 3 routes, 15% random, 20% a whole route;
   - recreate (`reinsert`): random order or most active days first (50/50); each customer goes to the best
     slot over at most `CAND_ROUTES` = 20 candidate routes (the routes of its neighbours) or to a new route
     while fewer than K run;
   - acceptance: SA, start temperature `TEMP_FACTOR` · cost / N (18, 065; was 6, 006), geometric to `TEMP_END` = 10⁻³ of it;
   - fleet minimisation (`fleetMin`, 050): at 40% of the time the route with the fewest customers is emptied
     and its customers reinserted with one route fewer (`FM_AT` = 0.4, `FM_BUDGET` = 0.5 s); rolled back
     unless the next `FM_TRIAL` = 1.5 s find a new best.
4. Output of the best solution found.

Route evaluation (the hot part):
- `GRoute` keeps the sequence and, per day, the sub-sequence of that day's active customers in a gapped
  per-day layout (`dseq`, `offV`, `lenV`, 045), with the simulated times of every day.
- **Exact τ** for a fixed sequence: τ = max(T, max_q(E_q − M)), where E_q is the earliest return on day q
  (`dayPass1`, `tauLow`); feasible iff every day's no-wait duration fits M (001).
- **Insertion** (`bestInsertImpl`, `fastSlot`, `laterSlotCost`): per slot and active day of c the cost change
  at the current τ in O(1) from stored times and lateness, an O(1) infeasibility test, lower-bound pruning
  against the best delta found so far (005, 010), incremental lateness when τ must move later (014);
  singleton costs cached (042).
- **Removal** (`removeMarked`): only the removed customers' days are re-simulated (046); `touch()` keeps a
  copy of every changed route for the rollback of a rejected move.
- Cost of a day = S_k + P_k · max(0, D − Dfree_k) + Σ w · lateness; k = urban if any urban customer runs that
  day. Verification builds `CHECK_*` compare the fast paths against the slow exact evaluation.

## 5. How to build and evaluate

```
tools/run_all.sh [IDEA] [TEST_GLOB]     # e.g. tools/run_all.sh 002   or   tools/run_all.sh - "t12*"
```
- Compiles `src/utvonal.cpp` with the judge flags (minus `-static -s`, which do not link on macOS) into
  `build/utvonal`, and `tools/checker.cpp` into `build/checker`.
- Runs every `task/t*.in` with a 10 s limit, `PAR` tests at a time (default 4 = the performance cores of the
  M5; more would put time-bounded runs on the slower efficiency cores), writes `out/<test>.out` and checks it.
  Prints a table and the sum of the 5 local scores (the example is excluded). A full run takes ~20 s.
- Appends `timestamp,commit,idea,test,feasible,X,GX,score,time_s` to `results/log.csv`. The commit gets a
  `-dirty` suffix if `src/` or `tools/` have uncommitted changes. **Commit before the logged run** so that the
  Evaluation can cite a clean hash.

Single tools:
- `build/checker INPUT OUTPUT`: format and hard-constraint check on every day, cost breakdown (base / km
  / lateness), cars per day, G/X, score. The last line is `RESULT feasible X G/X score base km pen car-days`.
  P is read as double (since 016): X equals the official evaluator / the judge to the cent.
- `python3 tools/analyze.py INPUT OUTPUT`: structure of a solution (car-days, fees / km / lateness, stops
  per car-day, D/Dfree, duration- and load-bound car-days, waiting; one line per route).
- `python3 tools/official_eval.py INPUT OUTPUT`: the cost according to `task/megjelenito.py` (set
  `MPLCONFIGDIR=$TMPDIR` in the sandbox).
- Debug build (solver progress on stderr): `g++-16 -std=c++20 -O2 -o build/utvonal_dbg src/utvonal.cpp`.
- `tools/compare.sh "BIN1 BIN2" "TESTS" "SEEDS" 4`: seed comparison of non-EVAL binaries (the binaries
  alternate; a test is a name in `task/` or a path to a `.in` file); score its saved output with
  `python3 tools/score.py FILE` (mean cost, seed sd, score for local tests, cost relative to the first binary).
- Grouped and village screening sets (gen3–gen6, not committed): `tools/gen_suite3.sh` regenerates them byte for
  byte; fixed-work rates in `tools/fw_calib_grouped.txt` (gen3/gen4/gen6) and `tools/fw_calib_village.txt` (gen5).
- Generated instances (017): `tools/gen_suite.sh` writes 8 instances like judge tests 1, 7, 11, 17, 20–23 to
  `gen/` (not committed, reproducible); `python3 tools/gen.py --help` for single ones. G = 1 there: compare
  costs only.
- **No judge-speed emulation any more (2026-11-20, user's decision, `44162ac`):** the `SLOW` factor of 012 is
  removed; the judge is not slower than the local machine (judge t24 213.5M vs local 213.1M for `2b6bb46`).
  Evaluate at full speed. Older idea files cite `SLOW=4` results; read them as "¼ of the compute".
- Offline analysis tools that need extra Python packages (e.g. `tools/sp_pool.py`, HiGHS) use a scratch
  virtualenv (`python3.13 -m venv`, pip outside the Bash sandbox, which breaks pip's TLS); never in the repo.
- Git commits/pushes need the SSH agent, which the Bash sandbox blocks: run them with the sandbox disabled.

`task/megjelenito.py` is the official visualiser/checker:
`python3 task/megjelenito.py task/t04_bekescsaba.in out.txt [--nap Q] [--png file.png]` (needs numpy, matplotlib).

### Benchmark protocol (since 2026-11-20 night, user's decision)

CPU is the bottleneck, so each idea gets the cheapest measurement that can decide it:

0. **Smoke test first, fail fast.** Before any run of minutes, a ~10 s version (one test, one seed, or a tiny
   limit) must show sane, non-zero numbers (feasible output, cost near the known values). An idea that does
   not work is recorded and dropped at once: no rescue iterations of a dead direction.
1. **Exact speedups** (same decisions, only faster): no seed runs. `FIXED_ITERS` identity check (`cmp` of the
   stdout, t04–t24 seeds 1–3, g20/g21/g22 seed 1; e.g. `build/x031/same.sh BIN`) plus a timing check of
   fixed-iteration runs (`FIXED_ITERS=15000`, user time, alternating, single copy). The cost effect follows from
   the time curve (half the compute ≈ −3 judge points, 030; double the compute only ≈ +1 to +1.5, see 7.).
2. **Screening** at full speed: 10 seeds, the target tests plus t24/t18 as the guard (big generated types
   g20–g23 for compute-related ideas). t04, t06, g01 (converged or insensitive) only in a final no-harm check.
3. **Read the paired statistics** of `python3 tools/score.py FILE` (per-seed cost change vs the first binary,
   mean ± standard error, t, iteration ratio): |t| ≥ 2 is a signal, below it noise. Worse with t ≥ 2 on a
   target test → dropped.
4. **Confirmation** (fresh seeds): 10–20 seeds on the target tests, t18 and t24, plus one no-harm pass of
   t06/t12. Keep only if no test is worse with t ≥ 2 and the target tests improve.
5. Only one idea's timed runs at a time. Whoever runs timed benchmarks holds the lock directory
   `build/bench.lock` of the main checkout (absolute path, also from worktrees): acquire with
   `until mkdir /Users/gmiszori/Documents/personal-projects/algopro-challenge-2026/build/bench.lock 2>/dev/null;
   do sleep 30; done` (as a background command or Monitor), release with `rmdir` right after the last timed
   run. Never wait with `pgrep -f PATTERN` loops: they match their own command line and never end.
6. **Commit and push regularly, without asking** (user's decision, 2026-11-20): after every meaningful step.
7. **Spend CPU only where the verdict needs it** (2026-11-21):
   - pure extra compute (an exact speedup, less construction time): measure the time or iteration ratio and
     take the cost effect from the compute curve (measured: ½× = −3 judge points (030); 10× = −2 to −4.5%
     cost on the big types (025), so 2× ≈ +1 to +1.5 points, not +3: a 5% speedup is worth ~0.1 point); seeds only for a short
     no-harm check where the change could matter otherwise (K-limited tests, grouped type);
   - sequential screening: 5 seeds first; stop for futility (|t| < 1 everywhere with a small effect) or harm
     (t ≥ 2 against us), never stop early for success; only then the remaining seeds;
   - one variant first (the middle value), more values only if it shows a trend;
   - pool across tests when the effect should be uniform, but still read the per-test rows (no test worse
     with t ≥ 2);
   - shorter time limits are no stand-in for 10 s runs (037: short runs fall into the bad basin more
     often); they are only for smoke tests.
8. **Fixed-work mode for search-behaviour screens (057, since 2026-11-21).** Non-EVAL builds count weighted
   work (insertion calls / positions / fast slots / propagations / simulations / copies) and, with
   `WORK_RATE` set, use a virtual clock `WORK_T0 + work / WORK_RATE` instead of the wall clock: a run is
   deterministic per seed and unaffected by load, so screens use all cores. `FW=tools/fw_calib.txt
   tools/compare.sh "BIN..." - "SEEDS"` (`-` = `tools/screen_tests.txt`, 11 tests); results are cached in
   `build/fw_cache` by binary hash, so the reference binary (`build/x055/fwbase`) is never re-run (macOS
   binaries differ per build: keep reference binaries). `python3 tools/score.py FILE --ref BIN` gives paired
   per-test and pooled statistics with the worst seed. Never for speed ideas (they stay timed). Converged tests
   (t04, t06, t12, g01) only in a no-harm pass. Procedure: 5 seeds (11–15) screen, then fresh seeds (16–25)
   to confirm: a 5-seed result can mislead on a single test (058: t24 +1.24% then −0.43%).
9. **Screen at the judge's compute level (065, since 2026-11-21).** The judge gives us ~0.4× the compute of the
   local M5 (its t24 mean over 8 submissions = local fixed-work at 0.33–0.5×). Search-behaviour screens use
   `FW=tools/fw_calib_judge.txt` (rates × 0.4); a check at full compute (`tools/fw_calib.txt`) guards against
   a faster final judge run.

### Roles in the ideas workflow (since idea 006)

- **Main chat = creative engine.** It analyses the results, decides what to try next and writes the idea file
  `ideas/NNN_*.md` (following `ideas/TEMPLATE.md`). The implementation notes must be precise enough for
  someone else to code the idea without further context.
- **Sonnet subagent = implementer.** For each idea the main chat starts a Sonnet subagent (medium effort) with
  the idea file. The subagent implements the idea in `src/utvonal.cpp`, checks feasibility on all tests (and
  exactness where the idea says so), commits the code, runs the logged evaluation (`tools/run_all.sh NNN`) and the seed
  comparison against the previous version (`tools/compare.sh`), and reports the raw numbers back. It does not
  edit idea files or CONCEPT.md. Exception: an idea that is mainly tricky exact or incremental evaluation code
  (like 005) gets a higher effort (Sonnet high or Opus), and its notes must include a verification step
  (a `CHECK_*` build compared against the slow exact path). The main chat skims the diff, not only the numbers,
  before writing the evaluation, so that a weak implementation is not recorded as a failed idea.
- **Main chat = evaluator.** It reads the report and writes the `Evaluation` section (numbers, verdict,
  lessons). It decides whether the idea stays or is reverted (failed ideas are reverted in code, the commit
  hash is kept). It updates CONCEPT.md (current best, ideas index, lessons), then thinks about the next idea.
- **Two ideas in flight (since 2026-11-20, user's decision).** At any time at most two ideas are active: one
  being benchmarked and the next one being written. Coding runs in parallel (the second implementer works in
  its own git worktree, Agent `isolation: "worktree"`); benchmarking does not: timed runs share the 4
  P-cores, so only one idea's timed runs (screening, confirmation, logged run) run at a time, and the second
  implementer waits for them to finish before its own timed runs (short `FIXED_ITERS` exactness runs are
  fine). More ideas in flight only build a queue: the CPU, not the coding, is the bottleneck (~25–45 min of
  timed runs per idea).

### Submissions

`tools/submit.py` submits `src/utvonal.cpp` to the judge (credentials from the environment variables
`ALGOPRO_USER`, `ALGOPRO_PASSWORD`; never in the repo), waits for the result and prints it, and appends it to
`results/submissions.csv`. `--dry-run` only checks, `--status` shows the latest submission. It refuses to
submit unless src/ and tools/ are committed and pushed and `results/log.csv` has a fully feasible run of the
same code. Rules: 2 minutes between submissions (5.9); the **last** submission decides qualification (5.4);
ties are broken by the time of the last submission, earlier is better (6.1); "methodically exploiting the
judge's answers" leads to disqualification (7.1). **Since 2026-11-20 evening (user's decision) probe
submissions are allowed**, e.g. a promising version before its local confirmation is complete. Still: never
choose parameters by judge results (7.1; single judge runs are noise of ±4–6% per big test anyway), decide by
local seed means, and before the round ends make the last submission the most robust validated version.

### Submission policy (since 2026-11-20 night, user's decision)

We may submit to the judge as often as the judge allows (every 2 minutes, `tools/submit.py`), without asking
the user, as long as the contest rules hold:
- submit versions that won the local comparison, or environment probes (like 030) that reveal nothing about
  the tests' content;
- never choose parameters or variants by judge results (rule 7.1, "methodically exploiting the judge's
  answers"); decisions come from local seed means. Single judge runs on big tests vary ±3–6% anyway;
- no repeated submissions of the same code to fish for a lucky leaderboard draw;
- the **last** submission is re-run on the hidden set: the user resubmits the best validated version manually
  before 2026-11-29 24:00 (probes are not followed by an automatic resubmission).
- **Choosing the final version: mean and worst case** (2026-11-21, discussed with the user). The hidden re-run is
  one draw per test. A fixed seed does not protect against a bad draw (it is one unseen outcome per new
  instance), and a fixed-work (deterministic) stop would risk a time-limit 0 on a busy judge; the solver stays
  time-based. Robustness comes from a lower spread of the algorithm itself: among candidates with similar seed
  means, prefer the one with the better worst seed (e.g. 20 seeds per test, compare mean and max cost).
  Volatile types today: grouped (g14/g19, bimodal, 2–4% sd) and the compute-bound big tests.

### Robustness rule (generalise, do not fit the local tests)

The preliminary leaderboard does not decide qualification: the **last submission** is re-run on a separate
hidden test set (organisers' email, 2026-11-20). The solver has to be good on every input of the 5 N groups,
not on our 5 local tests or the 25 preliminary ones.

- No per-test logic: never branch on test identity or on values that only identify a local test. Every
  parameter is one value for all inputs, scaled by instance quantities (N, Q, K, cost, fees), never tuned per
  test.
- Tune parameters only coarsely, and prefer values that improve every local test (seed means) over values that
  only win on the sum. Distrust an optimum that hangs on one test.
- A kept idea must not make any local test clearly worse (seed means), even if the sum improves.
- Cover both K regimes (K = N and K = max(⌊N/40⌋, 10)) and all N groups; we have one local test per group
  (t04, t06, t12, t18, t24), plus the generated suite `gen/` (017) for the types we lack.
- The final submission must be the most robust version, not the latest experiment: before the round ends
  (2026-11-29 24:00), resubmit the best validated version.

## 6. Current best

**Release candidate: `db8e15b`** (= `a95225a` + the decision-identical speedups 098/099, judge −8% time per
iteration; judge 93.63, one draw).

Previous candidate `a95225a` (= `c0589e7` + fleet cap during the fleet-minimisation trial (093);
judge 93.25 (one draw), test 19 G/X 0.970).

Previous candidate `c0589e7` (= `611f7fb` + string-heavy ruin mix (072): related 0.20 / strings 0.55 / random 0 /
whole route 0.25; judge-level screen −0.54% pooled (t −6.2, 20 seeds), g22 −1.7%; t12 +0.25% (t 1.6)), judge
92.68 (one draw; 21–23 drew low, 11/17/19 high).

Previous candidate `611f7fb` (= `9af89f4` + `TEMP_FACTOR` 18 (065) + customer renumbering for matrix locality
(067)), **judge 93.52** (one draw, best ever; judge times 9.986–9.995 s). 067 gives the judge +7% (t18) to +30%
(t24) work per second on the big tests at unchanged search quality per unit of work.

Previous candidate `9af89f4` (`SLACK_F` 1 (055), `RUIN_CW` 0.8 (058), `BACKUP_LITE` (059), search end 10.0 s),
judge 92.41 (one draw). Locally vs `8f09f60` (fixed-work, fresh seeds 16–25): pooled −0.81% (t −5.0), g17 −3.8%,
g21 −1.2%, g22 −1.1%, no test worse with t ≥ 1; no harm on t04/t06/t12/g01. Same code with 9.95 s (`bf094cc`):
judge 91.94. Previous best judge draw: `184b939`
92.71 (same search as `40e9b9b` with ~1.4× the compute). Judge draws of one algorithm vary by ±1 point in
total and ±3–6% on single big tests (test 22: G/X 0.875–0.943, 19: 0.90–0.97 over versions): choose the final
version by local seed means and worst seed, not by judge draws.

**Last submission: `75bc418` (idea 156: squeeze fallback when no start fits K; otherwise decision-identical to `05a94c5`; judge 94.60) = the recommended release candidate (the user decides).** Before: `247f100` (same source as `05a94c5`, resubmitted after the 155 probe, judge 94.71). Before: `05a94c5` (idea 154 = idea 153 + 32-bit route state, decision-identical, 2% faster on the judge, judge 94.88, best draw so far) = the recommended release candidate** (the user decides). Before it: `2776b6e` (idea 153, judge 94.43, bad draws on tests 12, 19, 21) (= `642145f` + fleet removal best of 3, local ≈ −0.06%). Previous release candidate: `642145f` (idea 139, judge 94.53) (= `4927b64` + code cleanup `3e85b12` + threshold accepting 139). Best judge score: `4927b64` (idea 133, 94.85) (= `76a762d` + stall reset 132 + RUIN_MAX 55, idea 133). Before: `76a762d` (idea 130, 94.31) (= `cc61550` + 125, the exact speedups 126/129 and the equivalent early rejection 130). Earlier note: The leaderboard's sublist shows 92.14 for our last submission (key 401),
`results/submissions.csv` 92.22: to check. Probes are not followed by an automatic resubmission (user's
decision): the user resubmits the release candidate manually before 2026-11-29 24:00.

Judge history: 94.53 `642145f` (139), **94.85 `4927b64` (133)**, **94.31 `76a762d` (130)**, 93.57 `b159fdb` (126), **93.90 `2032258` (125)**, **93.88 `cc61550` (114)**, 92.95 `eec79ee` (103, reverted), 93.63 `db8e15b` (098/099), 93.25 `a95225a` (093), 93.92 (user's submission of `2a78b53`, 072), 92.68 `c0589e7` (072), **93.52 `611f7fb` (067)**, 90.46 / 90.40 `56a9c65` / `642d08b` (fixed-work speed probes
066/067), 92.09 `6eca5ac` (065), 92.71 `184b939`, 92.41 `9af89f4`, 92.22 `8f09f60`, 92.09 / 92.29 `74f932b` (`SLACK_W` 0.3),
91.94 `bf094cc`, 91.76 `577d9ae` (`SLACK_F` 1), 92.15 `2b6bb46` (022), 92.06 / 90.86 `40e9b9b` / `d41bba9`,
91.72 `67cb2bb`, 91.62 `9aad334`, 91.01 `6ae65d1`, 90.68 `b2739b7`, 90.56 `671e2b9` (search end 10.0 s, only
5–12 ms margin, not kept), 89.11 `0765f5c` (thread probe 030), 89.16 (007), 88.16 (006), 82.64 (005), 80.40
(003), 41.23 (002), 3.91 (001). Per-test results in `results/judge/<commit>.txt`.

**Leaderboard 2026-11-21 afternoon:** 1. `ortru3189` 94.68, 2. `bambi3232` 94.41, 3. `marci5335` 94.26,
4. 93.79, 5. 93.55, 6. 93.10, 7. 92.77, **8. us 92.71**. The leader's per-test scores: 3.45 on test 22, 3.49 on 20,
3.53 on 23, 3.61 on 25 (we 3.0–3.6 there).

**Leaderboard 2026-11-21 morning** (best submission per team, 28 teams): 1. Bambi 94.41, 2. marciprim 94.26, 3. ' OR TRUE
94.20, 4. Csapatnév (Szilágyi Balázs) 93.79, 5. Brandschott 93.55, 6. Syntax United 93.10, **7. us 92.71**,
8. Lazy Ducks 92.40, 9. Travelling salesmen 90.30, 10. Bros 89.79. Data: `https://ranking.cms.algopro.hu/
scores`, per test `/sublist/<user>` (we are `claud8597`). The leaderboard shows each team's *best* draw, so
teams with many submissions look better than one draw of their code.

**Gap map** (our best submission vs the best of the top 5 per test; cost gap from (G/X)³):

| Test | Type | Us | Best | Cost gap |
|---|---|--:|--:|--:|
| 1–5, 9, 10, 12, 13 | small / t12 | = | = | 0 (everyone identical: converged) |
| 22 | urban, many windows, N 1350 | 3.12 | 3.64 Brandschott | ~5% |
| 17 | urban, N 825 | 3.55 | 3.93 | ~3.3% |
| 21 | scattered, K = 35 | 3.47 | 3.73 | ~2.4% |
| 19 | grouped, N 808 | 3.67 | 3.91 | ~2.1% |
| 24 | = t24 | 3.68 | 3.90 marciprim | ~1.9% (211.8M vs 215.9M) |
| 20 | urban, many windows | 3.40 | 3.57 | ~1.6% |
| 18 | = t18 (K = 22) | 3.82 | 3.99 ' OR TRUE | ~1.5% (70.36M ≈ G vs 71.39M) |
| 11, 14, 16 | scattered / grouped | | | 1–1.5% |

Best of the field on every test ≈ 95.4; the leader is 1.7 points (~2% cost on tests 11–25) ahead of us.
Readings: **t18 is a search gap** (10× our compute gains ≤ 0.7%, 025, the leader is 1.5% better in 10 s);
**t24 is an efficiency gap of ~3×** (our 10× would be −4.2%, the leader is at −1.9%); **urban types (17, 20,
22) are our weakest relative to the field**, with one team 5% ahead of everyone on 22. Using these numbers to
choose *which type to study* is diagnosis; parameters are still chosen by local seed means (7.1).

Local logged run of `2b6bb46` (seed 12345) for reference: t04 2,536,421.96 / t06 34,284,383 / t12 25,254,925 /
t18 71,304,621 / t24 213,119,912.

## 7. Ideas index

| # | Idea | Status | Result (one line) |
|---|------|--------|-------------------|
| 001 | [Foundation: checker, scorer, feasible baseline](ideas/001_foundation_baseline.md) | worked | All feasible, checker = official; local sum 0.428; singletons (K = N) and greedy (K-limited) are weak |
| 002 | [Consolidating cheapest insertion with exact τ](ideas/002_iteration_of_001_consolidating_insertion.md) | worked | Local sum 0.428 → 2.197; t24 504 → 38 cars/day; km + lateness now exceed the fixed fees |
| 003 | [Ruin and recreate with simulated annealing](ideas/003_iteration_of_002_ruin_and_recreate.md) | worked | Local sum 2.20 → 4.12, judge 41.23 → 80.40; lateness ≈ 0, t24 not converged |
| 004 | [Faster insertion: slot cache, duplicate positions](ideas/004_iteration_of_003_fast_insertion.md) | partial | Exact; iterations ×2.4–3.3 on t12/t18 but ×1.4 on t24; cost unchanged within noise |
| 005 | [Incremental slot evaluation with exact fallback](ideas/005_iteration_of_004_incremental_slot_eval.md) | worked | Iterations t24 ×2.8 (vs 004), t24 −3.4%; t06/t12/t18 unchanged |
| 006 | [Calibrate the SA temperature](ideas/006_iteration_of_005_sa_temperature.md) | worked | Start temp 0.002 → 6 · cost/N; seed means −1% to −5% on every test, 5-seed score sum 3.24 → 3.52 |
| 007 | [Ruin size, candidate routes, whole-route removal](ideas/007_iteration_of_006_ruin_knobs.md) | worked | RUIN_MAX 20 → 40 (other knobs kept); seed means better on every test, score sum 3.51 → 3.64 |
| 008 | [Larger ruins](ideas/008_iteration_of_007_larger_ruins.md) | failed | Ruin caps 40–140 and max(40, N/10) are a plateau; +0.006 on fresh seeds, reverted |
| 009 | [Occasional removal of big routes](ideas/009_iteration_of_007_big_route_removal.md) | failed | Selection +0.045, fresh seeds −0.047 (t24 +2.3%); default off |
| 010 | [Effective lower-bound pruning](ideas/010_iteration_of_007_effective_pruning.md) | partial | Exact (identical fixed-iteration costs); iterations t24 ×1.2–1.56, t18 ×1.1; cost neutral locally; kept |
| 011 | [Short construction phase](ideas/011_iteration_of_010_short_construction.md) | failed | +10% iterations, no measurable effect on fresh seeds (sum −0.007); default kept |
| 012 | [Judge-speed emulation, granular insertion](ideas/012_iteration_of_010_granular_insertion.md) | failed | `SLOW` emulation kept (reproduces the judge's t24); granular insertion ×1.45 iterations but t24 +1.7% at `SLOW=4`; off |
| 013 | [Regret insertion](ideas/013_iteration_of_010_regret_insertion.md) | failed | ×2.2–3.3 time per iteration, worse at both speeds (t24 +2%); off |
| 014 | [Exact speedups (flat days, O(1) later-τ, incremental insert)](ideas/014_iteration_of_010_exact_speedups.md) | worked | Bit-identical; t24 ×1.29, t18 ×1.13 iterations; with the 9.5 s search end judge 89.16 → 90.68 |
| 015 | [Cache-friendly matrices](ideas/015_iteration_of_014_cache_friendly_matrices.md) | partial | Exact; interleaved d/t kept (−6.5% time with 4 concurrent copies, neutral alone); Hilbert order slower |
| 016 | [Code review and cleanup](ideas/016_iteration_of_015_code_cleanup.md) | worked | Dead code of 008/009/012/013/015 removed (1592 → 1229 lines), decision-identical, same speed; P read as double |
| 017 | [Instance generator for the missing test types](ideas/017_iteration_of_016_instance_generator.md) | worked | `tools/gen.py` + 8-instance suite (`gen/`); big generated types lose 2–5% at `SLOW=4`; many windows → 41% duration-bound car-days |
| 018 | [Day-aware relatedness](ideas/018_iteration_of_016_day_related_ruin.md) | failed | Fresh seeds: g23 (rural, rare) −1.2%, others noise; −5–25% iterations; local sum ±; reverted |
| 019 | [Time-window relatedness](ideas/019_iteration_of_016_time_window_relatedness.md) | failed | Screening: worse on the targets g20/g22 (up to +1.5%, t = +3.6); reverted |
| 020 | [Early reject of a doomed recreate](ideas/020_iteration_of_016_early_reject.md) | partial | Iterations ×1.03–1.29 but no measurable cost change (t24 +0.1/+0.4%, wrong aborts at tariff switches); reverted |
| 021 | [Giant tour + optimal split start](ideas/021_iteration_of_016_giant_tour_split_start.md) | partial | Split start: t18 −2.3% (t = −3.8), start cost −18%; useless for K = N (too many routes) |
| 022 | [Split start only for K < N](ideas/022_iteration_of_021_split_start_k_limited.md) | worked | K = N identical; t18 −2.5% / −1.6%, g21 −2.4% (`SLOW=4`); judge 91.62 → **92.15** |
| 023 | [Re-split move](ideas/023_iteration_of_022_resplit_move.md) | failed | Worse on every test (t up to +9): only 1–5% of re-splits find a better cut, 6–20× the cost of an iteration |
| 024 | [Adaptive ruin weights (ALNS)](ideas/024_iteration_of_022_adaptive_ruins.md) | failed | t24 +1.0% (t = 2.1), nothing better; weights drift to disruptive ruins (accept-worse reward dominates); reverted |
| 025 | [Compute diagnostic (¼× / 1× / 2× / 10×, warm restart)](ideas/025_iteration_of_022_compute_diagnostic.md) | worked | Big types compute-bound (1×→10× −2.0 to −4.5%), t12/t18 basin-bound (≤ 0.7%; t12 always 25.2M); warm restart = one run of equal compute |
| 026 | [Use all cores (probe first)](ideas/026_iteration_of_022_all_cores.md) | failed | Probe never submitted: it could not tell "threads forbidden" from "wall-clock, ≥ 2 cores"; superseded by 030 |
| 027 | [Penalised duration and capacity](ideas/027_iteration_of_022_penalised_infeasibility.md) | failed | t18 −0.7% (t = −2.4) but t24 +49%: 5/15 seeds never feasible again (capacity excess, λ too slow) |
| 028 | [Split crossover pre-test](ideas/028_iteration_of_022_split_crossover_pretest.md) | failed | Child + burst +1.4 to +5.2% worse than the better parent + burst (142/144); no population |
| 029 | [Soft duration only, escalation](ideas/029_iteration_of_027_soft_duration_only.md) | failed | No stuck runs any more, but neutral everywhere (all t within ±1.4) at −5 to −23% iterations |
| 030 | [Visible thread probe](ideas/030_iteration_of_026_visible_probe.md) | worked | Judge: one shared core (busy 2nd thread halves us), hc = 2: parallel workers dead; half compute = −3.0 points (89.11) |
| 031 | [Exact insertion speedups](ideas/031_iteration_of_022_cache_and_lazy_insertion.md) | partial | Shared-day counting kept (exact, −3% t24, −12% g22, −10% t18); transposed matrix and lazy propagation do not pay |
| 032 | [Route pool + set partitioning (pre-test)](ideas/032_iteration_of_031_route_pool_set_partitioning.md) | failed | Exact SP over one run's pool: t24 −0.03% only; t18 (192k routes) intractable in 400 s |
| 033 | [Diagnostic: forced start route count](ideas/033_iteration_of_031_forced_route_count.md) | failed | t12 with 8–11 start routes ends at 25.30–25.69M (default 25.43M): not a route-count trap |
| 034 | [Fewer candidate routes](ideas/034_iteration_of_031_fewer_candidate_routes.md) | failed | 4 vs 20 candidates: +4% iterations on t24, ±10% noise on g22; later candidates are already pruned cheaply |
| 035 | [Sampled-day insertion in the hot phase](ideas/035_iteration_of_031_sampled_day_insertion.md) | failed | Every 3rd day of c in the first half: only +8% (t24) / +18% (g22) iterations; dropped after the smoke test |
| 036 | [Improvement-only route elimination](ideas/036_iteration_of_031_route_elimination.md) | failed | g14 +1.4 ± 2.1%, g19 −0.7 ± 0.7%; the bimodal bad outcomes of the new grouped type remain |
| 037 | [Independent restarts, best of R](ideas/037_iteration_of_031_restart_portfolio.md) | failed | R = 2/3 equal segments: no significant change on g11/g14/g19/t06/t12/t18; g14 +2.5% at R = 3 (short runs fall into the bad basin more often) |
| 038 | [Diagnostic: classical moves on the final solution](ideas/038_iteration_of_031_polish_diagnostic.md) | failed | Exact 2-opt / Or-opt / 2-opt* polish to convergence: t06 0%, t12 −0.006%, t18 −0.008%, g19 −0.011%, t24 −0.14%: the R&R optima are local optima for these moves |
| 039 | [Diagnostic: the price of consistency](ideas/039_iteration_of_038_price_of_consistency.md) | worked | Days solved alone: −3.7% (t06) to −13.8% (t18), almost all from 13–18% fewer car-days; our routes run every day, the per-day solutions follow the load |
| 040 | [Car-day ruin](ideas/040_iteration_of_039_car_day_ruin.md) | failed | Removing one route's customers of one day never empties a car-day for good (t12 stays at 190 car-days); smoke test only |
| 041 | [Routes assembled from per-day solutions (pre-test)](ideas/041_iteration_of_039_assemble_from_day_solutions.md) | failed | t12: assembled start 50.5M, after R&R 25.27M / 190 car-days (same basin); frequent customers (75% of visits) pin the car count |
| 042 | [Exact speedups: singleton cost cache](ideas/042_iteration_of_031_singleton_cost_cache.md) | partial | Kept the singleton cache (exact, t24 −4.8%, t18 −9.6%, g22 −1.8% time); backup pool, τ retime, reset order: no gain. Judge 90.86 (same decisions as 92.06: ±1 point judge noise) |
| 043 | [Temperature anchored to the best cost](ideas/043_iteration_of_042_best_anchored_temperature.md) | failed | Factors 10/15 neutral on 6 tests; 6 (colder) worse on g19 (+1.8%, t 3.6) and g20 (+0.7%, t 3.1): the schedule is on a plateau |
| 044 | [Short construction (re-test)](ideas/044_iteration_of_042_short_construction_retest.md) | worked | 1.0 → 0.15 s: +8–19% iterations, pooled −0.34% (g20 −0.75%, t = −3.2), g19 −2.9%; no harm on K-limited |
| 045 | [Gapped per-day layout](ideas/045_iteration_of_042_gapped_day_layout.md) | worked | Exact; insertions no longer move the other days: t24 −7.7%, t18 −17%, g22 −7.5% time |
| 046 | [Incremental removal after the ruin](ideas/046_iteration_of_045_incremental_removal.md) | worked | Exact; only the removed customers' days change: t24 −7.1%, t18 −9.8%, g22 −11.9% time |
| 047 | [Lateness slack (O(1) slot when no lateness changes)](ideas/047_iteration_of_046_lateness_slack.md) | failed | Exact, fires in 31–45% of slot evaluations but −1% time: `fastSlot` is memory-latency bound; τ-change retime also no gain |
| 048 | [More recreate orders (far / close first)](ideas/048_iteration_of_046_recreate_orders.md) | failed | 5-seed screen: g22 +1.5% (t 3.0), pooled +0.5%; stopped for harm |
| 049 | [Skewed ruin size (u², same max)](ideas/049_iteration_of_046_skewed_ruin_size.md) | failed | ×1.36 iterations but g22 +1.8% (t 4.1), pooled +0.6% (t 2.0): big ruins are worth their cost |
| 050 | [Fleet minimisation with trial rollback](ideas/050_iteration_of_046_fleet_minimisation.md) | worked | Force the smallest route out at 40%, roll back if 1.5 s find no new best: g14 −2.1% (t −2.2), g19 −1.9% (t −2.8), pooled −0.65% (t −3.0), no harm; judge 92.22 (one draw) |
| 051 | [Repeated fleet-minimisation attempts](ideas/051_iteration_of_050_repeated_fleet_minimisation.md) | failed | Attempts at 30/50/70%: pooled −0.13% (t −1.0) vs 050; not adopted |
| 052 | [Fleet minimisation: empty the sparsest route](ideas/052_iteration_of_050_fleet_route_choice.md) | failed | Fewest stops per car-day instead of fewest customers: pooled −0.37% (t −1.4), g22 +0.4%; not adopted |
| 053 | [Fleet minimisation: timing and frequent kicks](ideas/053_iteration_of_050_fleet_timing.md) | failed | At 25%: pooled +0.23%; kicks every 10% on mid-size tests: +0.09% (they sit in one deep basin) |
| 054 | [Stamped slot cache](ideas/054_iteration_of_046_stamped_slot_cache.md) | failed | Exact but +1–2% time: the per-call clear is cheaper than stamp loads |
| 055 | [Slack-aware insertion key](ideas/055_iteration_of_050_slack_insertion_key.md) | worked | Time price only on days within the free allowance (`SLACK_F` 1): pooled −0.61% (t −3.1, fresh seeds), g17 −3.3%; global time/distance/return terms hurt t24 |
| 056 | [Car-day minimisation](ideas/056_iteration_of_050_car_day_minimisation.md) | failed | Neutral: the no-new-car-day repair has no cost guard (g22 76.9M → 293M after the kick) |
| 057 | [Fixed-work benchmark mode](ideas/057_iteration_of_054_fixed_work_benchmark.md) | worked | Deterministic virtual clock, all cores, cached reference runs, paired pooled statistics (5.8) |
| 058 | [Cost-weighted ruin seeds](ideas/058_iteration_of_055_cost_weighted_ruin_seeds.md) | worked | `RUIN_CW` 0.8 with 055: pooled −0.81% (t −5.0) vs base, ~−0.2% on top of 055; g21/g22 −1.1 to −1.2% |
| 059 | [Sequence-only route backups](ideas/059_iteration_of_046_sequence_only_backups.md) | worked | Exact, −1.5 to −5% time |
| 060 | [Flat-time shadow price in the SA acceptance](ideas/060_iteration_of_055_flat_shadow_acceptance.md) | failed | +0.38% (0.3), +0.61% (1.0): acceptance must stay on the true cost |
| 061 | [Insertion blinks (SISR)](ideas/061_iteration_of_055_insertion_blinks.md) | failed | 0.01: +0.47% (t 1.9) |
| 062 | [Conditional second fleet attempt](ideas/062_iteration_of_050_conditional_second_fleet_attempt.md) | failed | Neutral: g14 −0.8%, g17 +0.8% |
| 063 | [Price for opening a route](ideas/063_iteration_of_050_new_route_penalty.md) | failed | g22 / g23 +1 to +3%: the rural parts need their routes |
| 064 | [No new route during the fleet trial](ideas/064_iteration_of_050_route_cap_during_fleet_trial.md) | failed | Keeps R − 1 routes but km rises as much as fees fall: the bad basin is the grouping, not the route count |
| 065 | [Judge-level screens; hotter start temperature](ideas/065_iteration_of_057_judge_level_compute_and_temperature.md) | worked | Judge ≈ 0.4× local compute; `TEMP_FACTOR` 6 → 18: −0.82% (t −5.0) at judge level, every test better, worst seeds much better; −0.50% at full compute |
| 066 | [Judge speed probe](ideas/066_iteration_of_030_judge_speed_probe.md) | worked | Fixed-work build timed on the judge: relative speed 0.71× (N 25) down to 0.44× (t24): the judge is memory-bound on the big tests |
| 067 | [Renumber customers for matrix locality](ideas/067_iteration_of_066_renumber_for_matrix_locality.md) | worked | Nearest-neighbour relabeling: judge work rate +30% on t24, +7% t18, −22% time on tests 21/23; quality per work neutral (+0.04%, t 0.4); judge 93.52 |
| 068 | [Packed 5-byte matrix](ideas/068_iteration_of_067_packed_matrix.md) | failed | Decision-identical; judge probe 10–15% slower on every test (shift/mask cost > smaller footprint after 067) |
| 069 | [Huge pages for the matrix](ideas/069_iteration_of_067_huge_pages.md) | failed | Decision-identical; judge probe within noise (±7% per big test) |
| 070 | [Bidirectional matrix rows, route leg arrays](ideas/070_iteration_of_067_bidirectional_rows_and_legs.md) | failed | Decision-identical; judge probe neutral |
| 071 | [Forward-slack propagation shortcut](ideas/071_iteration_of_067_forward_slack.md) | failed | Decision-identical; propagation steps −27%, local −2%, judge probe neutral |
| 072 | [String-heavy ruin mix](ideas/072_iteration_of_058_string_heavy_ruin_mix.md) | worked | rel/str/rnd/route .40/.25/.15/.20 → .20/.55/0/.25: −0.54% pooled (t −6.2, 20 seeds, judge level), g22 −1.7%; t12 +0.25%; judge 92.68 (one draw) |
| 073 | [Shaw ruin, recreate orders](ideas/073_iteration_of_072_shaw_ruin_and_recreate_orders.md) | failed | Window relatedness / far-first / tight-first orders: all within ±0.13% |
| 074 | [Whole-route ruin for big routes](ideas/074_iteration_of_072_big_route_ruin.md) | failed | `ROUTE_REMOVE_MAX` 70/100 +0.2–0.3%; route strings neutral; `RUIN_CW`, FM knobs neutral |
| 075 | [Polish phase (single relocations)](ideas/075_iteration_of_072_polish_phase.md) | failed | From 95%: −0.02% (t −3.7, negligible); from 80%: +0.15%; SA end is locally optimal |
| 076 | [Cooling schedule exponent](ideas/076_iteration_of_065_schedule_exponent.md) | failed | frac^1.5/2 neutral, ^0.7 +0.22% |
| 077 | [Light car-day ruin](ideas/077_iteration_of_072_light_carday_ruin.md) | failed | `CARDAY_P` 0.05 / 0.15: +0.08 / −0.05%, noise |
| 078 | [Route cap, route opening penalty](ideas/078_iteration_of_050_route_cap_and_opening_penalty.md) | failed | Cap at the best's fleet: g19 −1.3% but g22 +3.5%, g20 +2.6%; opening penalty: g19 −0.4 to −0.7%, g22 +0.6 to +1.0%; pooled neutral |
| 079 | [Prefix-sum lateness evaluation](ideas/079_iteration_of_071_prefix_sum_lateness.md) | failed | Decision-identical; propagation steps only −17% (late stops dominate), extra per-stop arrays +20% time |
| 080 | [32-bit route data](ideas/080_iteration_of_067_narrow_route_data.md) | failed | Decision-identical; judge probe −1.0% total (noise); reverted for the range risk |
| 081 | [Temperature without fees / anchored to the best](ideas/081_iteration_of_065_temperature_scale.md) | failed | Best-anchored factors 24/32/44: t24 +0.7 to +1.0%, pooled +0.1 to +0.2% |
| 082 | [O3 / unroll pragma on the judge](ideas/082_iteration_of_066_o3_pragma_probe.md) | failed | Judge probe +5.0% time (22 of 25 tests slower) |
| 083 | [Approximate lateness in the hot phase; phase-compute diagnostic](ideas/083_iteration_of_065_approximate_lateness_phase.md) | failed | Approximation +0.6 to +2.6%; diagnostic: +50% iterations in any third ≈ −0.3% (late third most reliable, t −8) |
| 084 | [Late-phase knobs re-screen](ideas/084_iteration_of_072_late_phase_knobs.md) | failed | `TEMP_END`, `RUIN_MAX`, shrinking ruin, `TEMP_FACTOR` per test: all at the optimum |
| 085 | [Detour tournament ruin seeds](ideas/085_iteration_of_058_detour_tournament_seeds.md) | failed | 20 seeds pooled −0.03%; g23 better, t18 / g14 worse |
| 086 | [Shortest day first in the pruning pass](ideas/086_iteration_of_070_shortest_day_first_pruning.md) | failed | Decision-identical but +7 to +22% positions evaluated |
| 087 | [Reuse insertion slots in insertCustomer](ideas/087_iteration_of_059_reuse_insertion_slots.md) | worked | Decision-identical, −1 to −2% time; profile: insertion search ~80% of the run |
| 088 | [Incremental pruning bound](ideas/088_iteration_of_010_incremental_pruning_bound.md) | failed | Decision-identical, −1 to −4% time, t24 +2.4% |
| 089 | [Realistic instance model and suite](ideas/089_iteration_of_017_realistic_instance_model.md) | worked (tool) | Real visits = daily customers + random sparse days (not periodic); `gen2/`, `-2` screens; all knobs at the optimum there too |
| 090 | [Far-first / tight-window-first insertion orders](ideas/090_iteration_of_089_insertion_order.md) | failed | −0.17% then −0.02% on fresh seeds |
| 091 | [Route-day concentration bonus](ideas/091_iteration_of_055_route_day_concentration.md) | failed | +0.3% to +8% |
| 092 | [Per-stop leg cache](ideas/092_iteration_of_067_leg_cache.md) | failed | Judge probe time ratio 0.998 |
| 093 | [Capped fleet trial](ideas/093_iteration_of_050_capped_fleet_trial.md) | worked | `FM_CAP` 2: the search cannot reopen a route during the trial; −0.09% mean of 4 screens, g19 up to −1.6%; judge 93.25 (test 19 G/X 0.970) |
| 094 | [Ruin probability by visit frequency](ideas/094_iteration_of_072_ruin_daily_share.md) | failed | Fewer daily customers in ruins +1.3 to +2.5%, fewer sparse ones +0.4 to +0.8% |
| 095 | [Neighbour positions first in the insertion scan](ideas/095_iteration_of_087_neighbour_positions_first.md) | failed | Decision-identical, local −3 to −7% time, judge probe +2.8% |
| 096 | [Fee-share gate for the fleet cap](ideas/096_iteration_of_093_fee_share_gate.md) | failed | Gated at 0.5/0.55/0.6: +0.03 to +0.16% vs cap everywhere (urban types lose the gain) |
| 097 | [No new route after a whole-route ruin](ideas/097_iteration_of_093_no_open_whole_route_ruin.md) | failed | −0.04% / +0.15%, high variance |
| 098 | [Closed-form delay propagation](ideas/098_iteration_of_071_closed_form_propagation.md) | worked | Decision-identical; per-stop wait sums make the propagation steps independent: judge −3.7% time |
| 099 | [Slot-index array, lazy slow-path caches](ideas/099_iteration_of_098_slot_index_and_lazy_caches.md) | worked | Decision-identical; judge −4.5% time (−8.0% with 098) |
| 100 | [Cheaper pruning pass](ideas/100_iteration_of_099_cheaper_pruning_pass.md) | failed | Decision-identical; per-slot bound, last-pruning-day-first, incremental known sum: −2% to +4% time |
| 101 | [Forced move: no no-op recreate](ideas/101_iteration_of_100_forced_move_no_op.md) | failed | No-op share 19–46% → 4–6%, but pooled +0.08% / +0.12% |
| 102 | [Chained fleet minimisation, grouped](ideas/102_iteration_of_093_chained_fleet_min_grouped.md) | failed | `FM_CHAIN_END` 0.6/0.8: +0.01 to +0.09% on the suite and on six new grouped instances |
| 103 | [Granular positions, time-window neighbours](ideas/103_iteration_of_012_tw_granular_positions.md) | failed | Model −0.26% (×1.1–2 iterations) but judge speedup only ×1.05: neutral at true speed; judge 92.95. Fixed-work overstates skip-type speedups |
| 104 | [Packed per-slot record](ideas/104_iteration_of_099_packed_slot_record.md) | failed | Decision-identical; judge probe ×1.065 time (slower on 19 of 20 tests) |
| 105 | [Reset to best late](ideas/105_iteration_of_093_reset_to_best.md) | failed | −0.03% (t −1.2 / −1.4), neutral |
| 106 | [Run-skipping propagation](ideas/106_iteration_of_098_run_skipping_propagation.md) | failed | Decision-identical; propagation steps only −3%, time +25–45% |
| 107 | [New-route ruin](ideas/107_iteration_of_093_new_route_ruin.md) | failed | +0.5 to +1.5% on village instances (more routes) |
| 108 | [Early branches](ideas/108_iteration_of_037_early_branches.md) | failed | Village generator (`--villages`, gen4/v19x): basins fixed in the first ~20%, warm starts keep them; B 2/3 −0.2/−0.3% (n.s.), v193 worse |
| 109 | [Mixed-route purge](ideas/109_iteration_of_108_mixed_route_purge.md) | failed | +0.4%; cannot leave the bad basin even from a warm start |
| 110 | [Lateness-heavy construction](ideas/110_iteration_of_108_lateness_heavy_construction.md) | failed | +0.5 / +0.8% |
| 111 | [Type-pure construction](ideas/111_iteration_of_110_type_pure_start.md) | failed | +0.1 / +0.6% |
| 112 | [Late acceptance](ideas/112_iteration_of_065_late_acceptance.md) | failed | +1.3 / +2.8% |
| 113 | [Pure-type early phase](ideas/113_iteration_of_111_pure_type_phase.md) | failed | −0.18 / +0.5 / +0.6% |
| 114 | [Extra candidate route](ideas/114_iteration_of_007_extra_candidate_route.md) | worked | Village customers saw ~3 candidate routes; +1 random route of neighbours 40–100: real tests −0.38% (t24 −1.5%), suite −0.15%; judge 93.88 |
| 115 | [String route fill](ideas/115_iteration_of_114_string_route_fill.md) | failed | +0.48% on the village set; 114 variants also worse |
| 116 | [Space-time neighbours](ideas/116_iteration_of_007_time_window_neighbours.md) | failed | +0.15 / +0.29% on many-window instances; 6× compute only −1.2% on r22 |
| 117 | [Rural-tariff candidates](ideas/117_iteration_of_114_rural_tariff_candidates.md) | failed | Judge 93.27 / 93.04; the tariff flip is not the test-19 gap |
| 118 | [Type-pure early phase (judge)](ideas/118_iteration_of_113_pure_phase_judge.md) | failed | Locally +0.26% on the village set (judge 94.23 / 93.70 not used for the decision) |
| 119 | [Fleet-min tries](ideas/119_iteration_of_093_fleet_min_tries.md) | failed | Grouped type: best 9 routes vs typical 10; more / earlier / second FM attempts all n.s. |
| 120 | [Temperature on the grouped type](ideas/120_iteration_of_065_grouped_temperature.md) | failed | `TEMP_FACTOR` 8 / 40, `TEMP_END` 1e-4 n.s. |
| 121 | [Population search (HGS style)](ideas/121_iteration_of_108_population_search.md) | failed | Narrower seed spread on the grouped type, mean −0.22% n.s.; other types +0.2% (t 2.5): only ~5 children in 10 s |
| 122 | [HGS feasibility at 10× compute](ideas/122_iteration_of_121_population_at_10x.md) | failed | Population = single search at 10× (+0.05 to +0.18%); single 10× vs 1× −1.8% on the grouped type; rewrite not started |
| 123 | [Many-window diagnosis, rural fee phase](ideas/123_iteration_of_109_diagnosis_many_windows_and_rural_fee_phase.md) | failed | r22: polish −0.06%, per-day solutions −8.4% (urban cars 7.3 vs 11/day), K cap +0.4 to +1.4%; split starts at K = N +0.28%; inflated S0 early: pooled ±0.1%, helps v191/x19e, hurts v193/x19b |
| 124 | [Sampled-day ranking](ideas/124_iteration_of_099_sampled_day_ranking.md) | failed | Rank positions on 4–8 sampled days: only t24 ×1.28 faster, quality per iteration worse |
| 125 | [Relative-load fleet target](ideas/125_iteration_of_093_relative_load_fleet_target.md) | worked | K ≥ N: remove the most underloaded route of its tariff class: y19 −0.85% (t −2.8), village −0.19% (t −2.6), neutral elsewhere; judge 93.90 |
| 126 | [Monotone lateness break](ideas/126_iteration_of_099_monotone_lateness_break.md) | worked | Exact: stop the position scan once c's own lateness bound reaches the best; r20 ×1.15, r22 ×1.09, others ×1.0; judge 93.57 |
| 127 | [Best of two half runs](ideas/127_iteration_of_121_best_of_two_half_runs.md) | failed | Grouped type: half run +1.5%, best of two halves +0.18% pooled |
| 128 | [Suffix sums for the propagation](ideas/128_iteration_of_098_suffix_sums_for_propagation.md) | failed | Exact, propagation steps −25 to −49%, but ×0.77–1.00: the streaming loop is cheaper than the suffix data |
| 129 | [Move-to-front day order](ideas/129_iteration_of_126_move_to_front_day_order.md) | worked | Exact, day evaluations −7 to −14%, ×0.99–1.04 |
| 130 | [Early rejection](ideas/130_iteration_of_003_early_rejection.md) | worked | Threshold drawn first, recreate stops once the move cannot be accepted: same rule, iterations ×1.04–1.18; screens n.s.; judge 94.31 (best draw) |
| 131 | [Decomposition re-solve](ideas/131_iteration_of_109_decomposition_resolve.md) | failed | Fresh sub-solve of the rural routes escapes bad basins (r19 s22 28.9M → 24.4M offline) but rarely beats converged routes: fresh seeds −0.04 / −0.33 / −0.11%, n.s.; reverted |
| 132 | [Stall reset; real urban radius](ideas/132_iteration_of_105_stall_reset_and_real_urban_radius.md) | worked | Generator `--urban-r real` (gen7, Pest-county distances: much more seed spread); reset to the best after 20% of the search without a new best: −0.03 / −0.05 / −0.11%, small safety net |
| 133 | [Larger ruin](ideas/133_iteration_of_007_larger_ruin.md) | worked | RUIN_MAX 40 → 55 (old knob re-swept after the speed-ups): suite −0.44% (t −5.3), grouped −0.36%, village −0.27%; judge 94.85 |
| 134 | [Ruin-size schedule](ideas/134_iteration_of_133_ruin_size_schedule.md) | failed | Linear ruin max 80→30 … 35→75: noise. Racing ruled out: cost at 10% of the search anti-correlates with the final cost (g23 −0.55, u17a −0.63); also ~15 knob variants re-swept without a signal |
| 135 | [O(1) no-lateness test](ideas/135_iteration_of_098_suffix_min_key.md) | failed | Exact (identity + CHECK_FAST) but time ratio 0.98–1.01; profile: bestInsertImpl 36%, fastSlot 28%, simulateDay 15%: no single hot spot left |
| 136 | [Sparse car-day ruin](ideas/136_iteration_of_056_car_day_ruin.md) | failed | Remove the customers of the sparsest route-day (tournament): −0.08 … +0.07%, noise |
| 137 | [Gated day-aware related ruin](ideas/137_iteration_of_018_gated_day_relatedness.md) | failed | Day neighbours with probability = share of neighbour pairs without a common day: g23 −0.29% (se 0.63), suites ±0.06% |
| 138 | [Split string](ideas/138_iteration_of_133_split_string_ruin.md) | failed | SISR split string: −0.03 … +0.08%; the ruin side is saturated |
| 139 | [Threshold accepting](ideas/139_iteration_of_065_threshold_accepting.md) | worked | Accept below cur + 2·T instead of SA: suite −0.14/−0.24%, gen7 −0.38%, grouped −0.18%, village −0.19% (fresh seeds); record-to-record worse; judge 94.53 (t24 bad draw, 216.3M) |
| 140 | [Threshold schedule shape](ideas/140_iteration_of_139_threshold_schedule_shape.md) | failed | Power schedule (1−frac)^p and `TEMP_END` under 139: stage-1 gen7 −0.48% (t −3.6, all 6 better) was noise (stage 2 +0.02%) |
| 141 | [Threshold distribution](ideas/141_iteration_of_139_threshold_distribution.md) | failed | Uniform wide / narrow thresholds: −0.15 … +0.07%, n.s. |
| 142 | [Knob re-check under 139](ideas/142_iteration_of_139_knob_recheck.md) | failed | `RUIN_MAX` 45/70, `FM_AT` 0.3/0.5: n.s. in stage 2; the stall reset never fires under 139 |
| 143 | [Ruin-size threshold](ideas/143_iteration_of_139_ruin_size_threshold.md) | failed | Threshold × (k/k̄)^±0.5…1: noise; acceptance-rate curves similar on all types |
| 144 | [Diagnostics: compute, tails, breakdown, route cap](ideas/144_iteration_of_039_diagnostics_compute_tails_routes.md) | diagnostic | 2× compute −0.5%, 4× −0.8%; urban many-window plateaus at −1…−2% even at 30× (method gap, not compute); tails matter only via the mean; a fixed route cap helps only when chosen in hindsight (grouped −0.3%), hurts urban (+0.4…+0.6%); the gap is still 039's car-days |
| 145 | [Bound before propagation (design check)](ideas/145_iteration_of_098_bound_before_propagation.md) | failed | Bound pass prunes 58–88% of positions but only 22–54% of the propagation steps: ≈ 1.1×, no 2× design; speed rewrite stopped |
| 146 | [t12 consistency diagnostic](ideas/146_iteration_of_039_t12_rural_diagnostic.md) | failed | Days alone: rural −2.79M, urban +1.33M (tariff shift); FM off ±0.3% n.s.; hybrid start with per-day rural groups 30.1M vs 25.3M, R&R back to 25.31M |
| 147 | [Core/flex start (t12)](ideas/147_iteration_of_146_core_flex_start.md) | failed | Frequent customers first as core routes, once-visited inserted: −0.21% (se 0.22); R&R returns to an identical structure (190 car-days) |
| 148 | [Return-time slack key](ideas/148_iteration_of_055_return_time_slack_key.md) | failed | Price the return-time increase (waiting included): gen7 −0.20% in stage 1, stage 2 +0.07%; r22 worse |
| 149 | [Small instances](ideas/149_iteration_of_127_small_instances.md) | failed | Test 7 always G/X 0.975: cooler start n.s.; best of two half runs g07 −0.18% (≈ +0.02 points) |
| 150 | [Big rural knobs](ideas/150_iteration_of_142_big_rural_knobs.md) | failed | t24 −1.1% / −1.0% (t −4) in stage 1 reversed in stage 2; t24 per-seed sd ≈ 1.3% |
| 151 | [Ruin knobs under threshold accepting](ideas/151_iteration_of_142_ruin_knobs_under_threshold.md) | failed | 15 SA-era knobs (ruin mix, seeds, route ruin size, temperature, trial): none better on suite, gen7 and grouped together |
| 152 | [Second fleet trial](ideas/152_iteration_of_093_second_fleet_trial.md) | failed | A second removal at 0.6–0.8: neutral to +0.12%; keeping the cap after it worse (gen7 +0.17%) |
| 153 | [Fleet removal: best of 3](ideas/153_iteration_of_125_fleet_removal_choice.md) | partial | Repair the 3 lowest-load route removals, keep the cheapest: below zero on all sets in both stages (≈ −0.06%) |
| 154 | [32-bit route state](ideas/154_iteration_of_066_int32_route_state.md) | partial | Decision-identical; judge probes: 2.1% faster on all 20 tests. Memory is not the judge bottleneck |
| 155 | [x86 target pragma](ideas/155_iteration_of_082_x86_target_pragma.md) | failed | avx2/bmi/popcnt probe: same decisions, judge time ×0.996 (0.93–1.12 per test): neutral |
| 156 | [Squeeze start under a route cap](ideas/156_iteration_of_093_squeeze_start_under_route_cap.md) | partial | As a better start for a binding cap +0.45% (stage 2, stage 1 −1.9% was luck); kept as a fallback when no start fits K: turns invalid outputs (0 points) into feasible solutions |

Status values: proposed / in progress / worked / partial / failed.

**Typical draws, not maxima (2026-11-22):** the per-test field maxima are the best of 20–433 submissions per
team, so they overstate every gap. Last 10 submissions per team: marci 94.95 (sd 0.21, max 95.42), quant 94.42,
ortru 94.13; our last 5 real draws mean 94.68 (94.43–94.88). Per test vs marci's typical draw we are behind by
+0.28 in total: 21 +0.13, 19 +0.12, 12 +0.05, 7 +0.04, 16 +0.03, 24 +0.03; ahead on 17 (−0.16). quant is
ahead on 20 (+0.13) and 22 (+0.05). On test 7 most top teams sit at 3.75 (≈ 13.79M) in most draws, we at
13.84M in every draw (a basin we never leave; our test-7-like proxies are converged and insensitive to
ruin size, insertion key and temperature, 156 notes). No team's typical draw is near 96.

**Where the points are (2026-11-21, see the gap map in 6):** tests 1–5, 9, 10, 12, 13 are identical for the
whole field (converged; t04 provably ~1% above G, t12 converges to 25.2–25.7M from every start, 025/033, and
every team is at ~3.6 there). The points are on tests 11–25 and a little on 6–7. Not all of it is compute:
t18 reaches ≈ G for other teams although 10× our compute gains ≤ 0.7% (a search gap); on t24 the leader
matches our ~3× compute (an efficiency gap); the urban types (17, 20, 22) are our weakest. Half the compute
costs 3.0 points (030), but 2× only gives ≈ +1 to +1.5 (025): exact 5% speedups are worth ~0.1 point each
(042–054 show the diminishing returns).

**Dead directions (do not retry without new evidence):** parallel threads (030: one core), soft constraints
(027/029), crossover (028), set partitioning over the pool (032), route-count starts (033), merging identical
days (no two days share an active set on any test), micro-optimising `bestInsertImpl` (031: ~4 ns per slot,
throughput-bound), transposed matrix (031), granular insertion (012), regret (013), adaptive ruin weights (024),
day/time-window relatedness (018/019), larger ruins (008), smaller/skewed ruins (049), more recreate orders
(048), fewer candidate routes (034), repeated or retimed fleet minimisation (051/053/062), stamped slot cache (054), shadow prices in the SA
acceptance (060), insertion blinks (061), car-day kicks without a cost guard (056).

**Next candidates** (bigger bets, time-boxed, aimed at the gap map; the small-speedup stream is exhausted):
1. **t18 search gap** (local, real G, other teams ≈ G): long offline runs (many seeds, 10–100× compute, warm
   restarts) to find our best reachable t18 solution and compare its structure (routes used of K = 22,
   τ, waiting, lateness, D/Dfree per car-day) with the cost at G. Goal: name the move or structure we miss.
2. **Urban types (g17, g20, g22)**: where the cost goes (fees / km / lateness / waiting, duration- and
   window-bound car-days), and why one team is 5% ahead on many windows + fixed τ (test 22).
3. **Core-loop redesign for ~2–3× on big instances** (t24 efficiency gap), not 5% micro-speedups.
4. **Fixed-work benchmark mode** (see 5.7) so that screening can use all cores, or a rented many-core machine
   (needs the user's decision).

## 8. What worked / what did not

_(Short, cumulative lessons; details live in the idea files.)_

- (001) Float vs double P is irrelevant (≤ 2 units on 2.7·10⁹). Per the organisers' correction the judge uses
  double; since 016 the solver and the checker do too.
- (001) Greedy insertion that opens a route only when nothing fits produces huge lateness: 50–60% of the cost
  on t12/t18, with only about 60–70% of the K routes used.
- (001) The exact optimal τ for a fixed sequence is `max(T, max_q(E_q − M))`, where the return time on day q is
  `max(τ + D_q, E_q)`. The route is feasible iff every `D_q ≤ M`. Used since 002.
- (002) Consolidation is the main lever: cheapest insertion by real per-day cost (open a route only when
  cheaper) gives 5× on the local sum. Afterwards km over the allowance and lateness dominate (t24: km 258M,
  lateness 131M, fees 145M), with fewer cars than G implies (38 vs ~54/day) → routes too long and too late.
- (002) Multi-start (noisy farthest-first orders) helps: −13% t06, −15% t12, −5% t18, 0% t24 (only 104 starts
  fit). Construction noise is large → local search should pay off.
- (002) The first run of a freshly built binary on macOS can take 0.3–1.5 s longer (seen 8.79 s and a 10 s
  timeout on the tiny example). (Since `6ae65d1` the search ends at 9.95 s by the user's decision; `run_all.sh`
  guards locally with 11 s because of this macOS overhead: read its time column against 10 s.)
- (003) Ruin and recreate (related/string/random/route removal, neighbour-restricted cheapest insertion, SA
  with T0 = 0.002·cost/N) is the main engine: judge 41 → 80. Lateness becomes negligible; cost ≈ half fees,
  half km.
- (003) Run-to-run noise on big tests is ±3%: compare ideas over several runs/seeds.
- (003) The big tests are iteration-bound (t24: 4.8k iterations in 7.5 s, still improving).
- (004) Results depend on CPU load (time-bounded search): compare means over seeds, ≤ 4 parallel runs.
- (005) Exact incremental insertion: fast path at the current τ, O(1) infeasibility test via the no-wait
  duration, lower-bound pruning, incremental lateness on a later τ. `CHECK_FAST` verifies it.
- (004/005) More iterations help t24 but not t06/t12/t18 → next gains must come from the search design.
- (006) The SA start temperature must be of the order of route-day fees: 6 · cost/N (was 0.002 · cost/N,
  a near-pure descent). Broad optimum (3–10), gains on every test (t24 −5%, t18 −4%), smaller seed spread.
  Sweeps on time-bounded runs need ≥ 5 seeds.
- (007) Ruin size 20 → 40 helps every test despite −40% iterations; 10 is worse. (Bracketed later: 40–140 is a plateau, 008; smaller or skewed ruins worse, 049.)
- (007) A run killed at 10.02 s on t00 was macOS launch overhead of a freshly built binary (first run
  +0.2–1.5 s, before the solver's clock starts), not the solver; the judge (Linux) is not affected. When a
  first run of `run_all.sh` fails on time only, rerun that test before suspecting the code.
- (after 007) **G is not always reachable.** t04 (N = 25) gives exactly 2,536,421.96 in every version since 003
  and on every seed (hot SA, millions of iterations on 25 customers); forcing one route (K = 1) costs 2,670,459.
  So this is very likely the optimum, and G = 2,510,000 is about 1% below it (score 0.969 at best). All local G
  values are round numbers with 3 significant digits (2.51M, 33.6M, 24.4M, 70.3M, 210M), so G seems to be a
  rounded target, not a solution's cost. 100 points is out of reach; the realistic goal is the high 90s,
  i.e. G/X ≈ 0.99 everywhere. Weakest local test: t12 (K = 11, mostly urban), G/X 0.954. (2026-11-21
  leaderboard: other teams score 4.00 on tests 13–15 and 3.99 on 18 (= t18), so G is reachable there; t12 is
  ~3.6 for every team.)
- (008) Ruin caps 40–140 are a plateau. Winner's curse: the best of several configs on the same seeds looks
  ~0.05 better than it is; confirm winners on fresh seeds (6–10) and apply the 0.03 rule there.
- (judge, 007 submission, `results/judge/8866171.txt`) Per-test G/X on the 25 preliminary tests: the small and
  medium tests (1–10) score 0.91–0.97, one test is above G (13: G/X 1.0085, so G can be beaten), but the large
  ones (mostly 11–24) score only 0.71–0.87. Judge test 24 (= local t24) cost 225.0M on the judge vs
  213.9–221.9M in every local run of the same code → the judge machine is probably slower, and the big,
  iteration-bound tests suffer most. Speed on large N is now the biggest lever (not tuning by judge results:
  this is a diagnosis of the size category, see rule 7.1). **(Superseded: the judge is not slower, see 5 and
  the `b2739b7` entry below; the 225.0M was a bad draw.)**
- (009) Removing big routes whole helps only t18 and costs t24 iterations; failed on fresh seeds.
- (010) Exact speedups are verified with `FIXED_ITERS` (identical costs) and `CHECK_*` builds. The fixed
  per-day lower bound gives t24 ×1.2–1.56 iterations; rebuild + day simulations are now ~30% of the time.
- (010) `tools/compare.sh` used to run all jobs of one binary before the next (load drift bias); the binaries
  now alternate.
- (011) A shorter construction phase (+10% iterations) is not measurable on 10 seeds. Selection runs on 5
  seeds produced false winners three times (008, 009, 011): use them only for screening.
- (012) **(Superseded 2026-11-20, `44162ac`: the judge is not slower; `SLOW` is removed.)** ~~The judge runs our big tests at ~1/4 of local speed.~~ Scaling `elapsed()` by 3–5 gives the judge's
  t24 cost (225M vs 214–217M at full speed); t24 cost per halving of the time ≈ +2–2.5%. t06/t12/t18 cost
  the same on the judge (not iteration-bound). This, not the instance types, explains the judge's 0.71–0.87
  on tests 11–25. Local full-speed runs hide speed effects: evaluate at `SLOW=4` as well.
- (012) Granular insertion (only positions next to a geographic neighbour) fails: neighbours in the full
  sequence are neighbours only on shared days. At `SLOW=4` too, RUIN_MAX 40 beats 20 and 10 (despite
  ×1.6–2.4 iterations) and TEMP_FACTOR 1.5–6 is flat: quality per iteration matters more than iteration count.
- (analysis after 012) In every local test the fixed fee is about the price of the free distance
  (t24: S0 = 100,000 vs 0.426 · 241 km = 102.7k; S1 = 43.7k vs 0.449 · 106 km = 47.6k), so a car-day costs
  ≈ P · max(Dfree, D): on K = N tests the fleet size is almost free and **total km is the objective**. t24
  (logged 012off run): fees 101.2M, km 114.6M, lateness 0.8M, unused allowance 0.3M; 28 routes of 24–68
  customers run every day, many duration-bound on 5–23 days, others leave at T and wait 2–5 h a day.
- (after 013) Intra-route 2-opt/or-opt (1–3 blocks) on final solutions gains only 0.002–0.018%: the order
  within a route is already optimal; the gaps are in the assignment of customers to routes and in speed.
- (judge, `b2739b7`) The judge's speed varies between submissions: same code and seed, local vs judge t24
  211.3M vs 210.7M this time (007: 213.9M vs 225.0M). (Later: the judge is not slower at all, `SLOW` removed;
  evaluate at full speed.) Single judge results on big tests vary by ±3–6% (chaotic trajectories): never read
  per-test judge changes as effects of an idea.
- (016) Local solutions (structure analysis): t12 (K = 11) uses only 7 routes and t18 (K = 22) only 13, every
  route runs every day at 1.5–3× the free allowance; mean waiting 2.7–3.4 h per car-day; 15% of t18's
  car-days are duration-bound, capacity almost never binds. 67–77% of the t12/t18 customers are active on
  exactly one day ("rare visits"); t24's customers are active every 3rd/6th/9th day. Local windows: only 11–26
  distinct, mostly 8–11 h (urban) and 8–14 h (rural).
- (021/022) **When K binds, the start matters**: greedy insertion with few routes ends in a worse basin; an
  exact DP split (route-count dimension) of a sweep tour starts 18% cheaper on t18 and stays ~2.5% better after
  the whole search. Without a route limit the split cuts too many routes (insertion is better for K = N).
- (020) More iterations (×1.2 on t24) without a measurable cost gain: early-reject's few wrong aborts (rare
  tariff-switch improvements) may cancel it; iteration count alone is not the lever it seemed.
- (025) **Compute is the lever on the big types, not on t12/t18.** 1× → 10× compute: t24 −4.2%, g22 −4.5%,
  g20/g21/g23 −2.0 to −2.4%; ¼× (judge speed) → 1× another −1.8 to −4.0%. t12 (K = 11) reaches 25.2M on
  every seed at 10× (sd 0.06%): one basin, G = 24.4M is out of reach of more iterations. A reheated warm
  restart is worth exactly its extra compute (= one run of twice the time). Non-EVAL builds read a start
  solution from `INIT=FILE` (skips the construction).
- (027/029) Soft duration/capacity with adaptive penalties does not help: with a slow λ schedule t24 gets
  stuck infeasible (5/15 seeds); with an escalation it is neutral everywhere. The basin problem of the
  K-limited tests is not caused by the hard M/C limits.
- (028) OX crossover of angle-ordered giant tours + split + R&R burst is 1.4–5.2% worse than the better
  parent + the same burst: crossover does not pay at our compute budget.
- (026) The probe as committed cannot tell "threads forbidden" (the `system_error` is swallowed, the solver
  runs alone) from "wall-clock with ≥ 2 cores": both give normal scores. A probe must fail visibly (e.g. a
  non-zero exit) when the thread cannot start.
- (030) **The judge gives us one core**: a busy second thread halves the solver's CPU (reported times = our
  wall-clock search end, `hardware_concurrency()` = 2). Parallel workers are dead. The same submission measured
  the compute sensitivity directly: ~half the compute → 92.15 → 89.11 (−3.0 points, tests 11–25). Speed of
  the core loop is the main lever (2× ≈ +2–3 points).
- (trajectory, seed 1) t24 best 234.1M at 1.5 s, 218.2M at 4.5 s, 216.0M at 6.5 s, 215.7M at 9.5 s: the
  search is nearly flat in its last 3 s (cold); g22 likewise. 73% of the iterations are accepted.
- (034/035) Iterations per second cannot be raised much by cutting one part of an iteration: fewer candidate
  routes +4%, sampled days +8–18%.
- (032) Set partitioning over the routes of one run finds almost nothing (t24 −0.03%): one SA trajectory is one
  basin. Exact SP is intractable for the 200k-route pools of the K-limited tests.
- (033) t12 does not depend on the start's route count (8–11 routes → 25.30–25.69M); with 025 this makes t12
  converged in practice.
- (031/032 analysis) Every day has a distinct active customer set on every local and generated test (no
  day-merging speedup). The winning reinsertion route is the first candidate in 67–83% of the reinsertions
  on t12/t18/t24 (29% on g22), within the first 5 in 92–100%.
- (055) A time price in the insertion key helps only where distance is free (car-days within the allowance):
  g17 −3%; a global time, distance or return term double-counts against the real km price (t24 worse).
- (058) On mostly urban types 9–14% rural customers carry 48–68% of the cost: aiming ruin seeds at
  expensive routes pays on g21/g22 (−1.1%). 5-seed screens can mislead on one test; confirm on fresh seeds.
- (060, 061) The SA acceptance must stay on the true cost (shadow price harmful), and the recreate needs no
  extra noise (blinks harmful).
- (056, 062) Extra fleet or car-day kicks are neutral: without a cost guard the repair is a random kick.
- (065) Our results vary a lot between runs: the per-test best of our judge draws sums to 94.50 (leader
  94.68), the mean to 91.38. The basin (the grouping of customers into routes) is fixed by 20–25% of the search;
  on t24 the bad runs pay 8–10M more fees for 75–115 more car-days. The judge gives ~0.4× the local compute;
  at that level a hotter start (`TEMP_FACTOR` 18) lowers mean and worst seeds on every test.
- (066, 067) The judge is memory-bound on the big tests (its relative speed falls with the matrix size), so cache
  locality is worth real compute there even when the M5 shows nothing. Measure it with fixed-work judge probes
  (deterministic run, same cost as locally, read the time column), never with local timings.
