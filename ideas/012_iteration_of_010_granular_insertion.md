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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
