# 012 – Judge-speed emulation and granular insertion positions

- **Parent:** 010 (current code `c43c0c0`, same behaviour)
- **Date:** 2026-11-20

## Idea

Two parts:

1. **Judge-speed emulation (evaluation tool).** In non-EVAL builds, the environment variable `SLOW` (default 1)
   multiplies `elapsed()`: the solver behaves as on a machine `SLOW` times slower (every phase, the SA schedule
   included, gets `1/SLOW` of the real compute). Large tests are then evaluated at `SLOW=4` as well as at
   `SLOW=1`.
2. **Granular insertion.** In ruin and recreate, `reinsert(c)` tries only the positions of a candidate route
   that are next to one of c's `GRAN` nearest neighbours (plus the first and the last position), instead of
   every position. The construction and the fallback scan (no feasible position among the candidate routes)
   keep the full scan.

## Why

- **The judge is about 3–4× slower than our machine on the big tests.** Calibration (main chat, 2026-11-20):
  the 007 code on t24 with `elapsed()` scaled, mean over seeds 1, 2, 3, 12345: `SLOW=3` 221.5M, `SLOW=4`
  226.5M, `SLOW=5` 227.1M, `SLOW=6` 227.5M; the judge gave 225.0M for the same code and seed (local
  seed 12345 at full speed: 213.9M). Cutting the time budget shows the same: t24 mean cost (4 seeds) with
  search times 7.5 s / 3.5 s / 2 s / 1 s = 216.9M / 219.2M / 223.1M / 227.9M (−2..−2.5% per doubling).
  t06/t12/t18 cost the same on the judge as locally: they are not iteration-bound. This explains why the
  judge's large tests (11, 13–25, N 443–1433, mostly K = N) score 0.71–0.87 while local t24 scores 0.95: on
  the judge they get about a quarter of our iterations.
  So **speed on large N is worth ~2% cost per doubling on the judge**, but invisible in local full-speed runs
  (010, 011). We need the emulation to see it. (This uses one existing judge result as a diagnosis of the
  machine, not for tuning; no new submissions.)
- **Where the time goes** (profile of 010 on t24): the insertion scan in `reinsert` is ~68% of all samples
  (`bestInsertImpl` incl. its slow path: `dayCost`, `dayPass1`, the `build` lambda, memmove), the rebuild
  after an insertion ~17%. For every removed customer about 5–20 candidate routes × ~45 positions × ~16 active
  days are evaluated (pruning helps, but most positions are far from c and hopeless).
- Granular neighbourhoods are the standard remedy in large VRP local search: good insertions are almost always
  next to a near customer. With `GRAN` ≈ 10–20 a route offers only ~4–16 positions instead of ~45, so the scan
  should become 2–4× cheaper, i.e. ×1.5–2 iterations on t24.
- Risk: time windows can make the best position not adjacent to a geographic neighbour, and the day
  subsequences have other neighbours than the full sequence. The first/last positions and the full fallback
  limit the damage; the experiment decides.

## Expected effect

- Iterations at `SLOW=1`: t24 ×1.5 or more, t18 ×1.3 or more.
- At `SLOW=4` (judge emulation): mean cost t24 −1.5% or better, t18 not worse; sum of seed-mean scores
  (t06, t12, t18, t24) +0.03 or more.
- At `SLOW=1`: no test's mean cost more than 1% worse.

## Implementation notes

1. **SLOW (separate commit, `feat: judge-speed emulation via SLOW for non-EVAL builds`):**
   ```
   #ifdef EVAL
   static const double SLOW_F = 1.0;
   #else
   static const double SLOW_F = getenv("SLOW") ? atof(getenv("SLOW")) : 1.0;
   #endif
   static double elapsed() { return SLOW_F * chrono::duration<...>(...).count(); }
   ```
   (Initialisation order: `SLOW_F` must be initialised before anything calls `elapsed()`; define it right after
   `START`.) `tools/compare.sh` passes the environment through, so `SLOW=4 tools/compare.sh ...` works; check
   that a `SLOW=4` run ends after ~2.1 s real time and prints the usual `R&R:` line. Document `SLOW` in a
   comment next to `elapsed()`. Build the baseline binary from this commit: `build/v012base` (non-EVAL).
2. **Granular insertion:** macro `GRAN` (default 0 = off = today's behaviour, every position).
   - `bestInsertImpl` gets an optional filter (e.g. a pointer `const char *nearMark`, null = all positions,
     where `nearMark[x] == 1` iff customer x is among the first `GRAN` entries of `nbr[c]`). A position p of
     the route (0..m) is *allowed* if p == 0, p == m, `nearMark[seq[p-1]]` or `nearMark[seq[p]]`.
   - **Careful with the duplicate-position skip:** today the loop skips p when `seq[p-1]` shares no day with
     c, because p is then identical to p − 1 for every day of c. Positions form classes of identical positions
     (a new class starts at p whenever `activeMask[seq[p-1]] & activeMask[c]` is non-zero). With the filter, a
     class must be evaluated (once) iff **any** of its positions is allowed. Do a pre-pass over p to mark the
     classes, then evaluate each allowed class at its first position (as today). The `cnt[]` updates must still
     run for every p.
   - In `reinsert`: build `nearMark` for c once (set before, clear after; a static `vector<char>` of size
     N + 1), use the filter for the scan of the candidate routes `cand`. The fallback `if (bestR < 0)` scan over
     all routes uses no filter (full positions). `construct()` uses no filter.
   - `CHECK_PRUNE` must still work (the reference run gets the same filter).
3. **Exactness of the default:** with `GRAN` 0, `-DFIXED_ITERS=3000` seeds 1–3 on t06, t12, t18, t24 must give
   costs identical to `build/v012base` built with the same flag. Report them.
4. **Selection run (screening only):** non-EVAL binaries for `GRAN` 0 (baseline), 8, 16 (name them e.g.
   `build/g_0`, `build/g_8`, `build/g_16`). Run `tools/compare.sh` on t06, t12, t18, t24, seeds 1–5, at most 4
   parallel, **twice**: with `SLOW=4` and with `SLOW=1`. Score both with `python3 build/score.py`. Candidate =
   the best `SLOW=4` sum among 8 and 16 that is not more than 1% worse on any test at `SLOW=1`.
5. **Deciding run (fresh seeds 6–15, 10 seeds):** candidate vs baseline, again at `SLOW=4` and at `SLOW=1`.
   Keep if: the `SLOW=4` sum is > +0.015, no test's mean cost is more than 1% worse in either regime.
6. Check t00 and t04 with run_all (feasible; t04 must stay at 2,536,421.96).
7. If kept: set the `GRAN` default, commit (`perf: granular insertion positions in ruin and recreate
   (idea 012)`), `tools/run_all.sh 012` (if only the first test fails on time, rerun it), commit
   results/log.csv, push. If not kept: the default stays 0, commit the macro (`refactor:`), push.
   Never commit `task/` (the PDF there has a local modification that is not ours to commit) or `.env`.
8. Report: the score.py tables of all four runs (selection/deciding × SLOW 4/1), mean iterations per test and
   config in each run, the FIXED_ITERS exactness numbers, and the diff summary.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `ecfbd02` (SLOW emulation, kept), `d531ba5` (macro `GRAN`, default 0 = the 010 behaviour; GRAN
  not kept). Logged run of `d531ba5` with GRAN off: idea `012off` (first run of the parallel `run_all.sh`,
  commit `48f677d`).
- **Results:** logged run (GRAN off, same behaviour as 010):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.52 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,402,599.09 | 0.9767 | 0.931631 | 8.58 |
| t12 | 25,276,770.53 | 0.9653 | 0.899507 | 8.58 |
| t18 | 72,128,134.18 | 0.9747 | 0.925874 | 8.58 |
| t24 | 216,650,704.54 | 0.9693 | 0.910705 | 8.58 |

  Exactness: GRAN 0 with `FIXED_ITERS=3000`, seeds 1–3: costs identical to the SLOW commit on t06, t12, t18,
  t24 (e.g. t24 223,918,714 / 228,564,982 / 220,551,785). `CHECK_PRUNE` + `CHECK_FAST` with GRAN 8/16: no
  abort; GRAN outputs feasible.

  Selection run, seeds 1–5 (mean cost / mean score; sum over t06, t12, t18, t24):

| Config | SLOW | t06 | t12 | t18 | t24 | Sum |
|---|--:|--:|--:|--:|--:|--:|
| GRAN 0 | 4 | 34.36M | 25.72M | 73.92M | 225.79M | 3.457 |
| GRAN 16 | 4 | 34.43M | 25.63M | 74.01M | 227.99M | 3.433 |
| GRAN 8 | 4 | 34.47M | 25.60M | 76.50M | 233.72M | 3.297 |
| GRAN 0 | 1 | 34.40M | 25.77M | 72.86M | 217.42M | 3.583 |
| GRAN 16 | 1 | 34.35M | 25.43M | 72.07M | 218.55M | 3.634 |
| GRAN 8 | 1 | 34.38M | 25.62M | 74.16M | 226.62M | 3.447 |

  Deciding run, seeds 6–15, GRAN 0 → 16: `SLOW=4` t06 34.43M → 34.47M, t12 25.61M → 25.54M, t18 73.68M →
  74.25M, t24 222.92M → 226.83M (+1.7%), sum 3.501 → 3.442 (−0.059). `SLOW=1` t18 72.84M → 73.62M, t24 217.30M
  → 219.23M (+0.9%), sum 3.622 → 3.572. Iterations with GRAN 16: t24 ×1.41–1.45, t18 ×1.2, t06/t12 ×1.1–1.2.
  At `SLOW=4` the baseline does ~4.2–4.8k iterations on t24 (18–19k at `SLOW=1`).

  Follow-up screening by the main chat (`SLOW=4`, seeds 1–5, GRAN off): TEMP_FACTOR 6 / 3 / 1.5: sum 3.457 /
  3.419 / 3.421 (t24 225.8M / 227.3M / 224.9M, t18 73.8M / 74.2M / 75.1M); RUIN_MAX 40 / 20 / 10: sum 3.457 /
  3.373 / 3.280 (t24 225.8M / 228.9M / 231.4M) although the iterations rise ×1.6 / ×2.4. An `O3,unroll-loops`
  pragma: same fixed-iteration time and cost.

- **Verdict:** failed (granular insertion); the SLOW emulation worked and stays as the evaluation tool.
  `SLOW=4` reproduces the judge's t24 cost (225.0M for 007): baseline 222.9–225.8M.
- **Lessons:**
  - Restricting insertion positions to geographic neighbours loses good positions: a position next to a
    neighbour in the full sequence is next to it only on the days both are active. ×1.45 iterations did not
    make up for it, at either speed.
  - Even on the slow judge, big ruins win over cheap iterations (RUIN_MAX 40 beats 20 and 10), and the SA
    temperature is flat. Quality per iteration counts more than iterations: the next gains have to come from
    better recreate decisions or from exact speedups, not from cheaper, cruder moves or parameter tuning.
