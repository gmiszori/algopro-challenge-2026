# Project instructions

**Read `CONCEPT.md` first.** It describes the problem, the limits, the architecture, how to build and evaluate,
the current best scores and the index of all ideas tried so far.

The authoritative problem statement is the original Hungarian PDF: `task/utvonal.hu.pdf`. The summary in
`CONCEPT.md` is a translation and may differ in details; when in doubt, read the PDF.

## Ideas workflow

We solve the problem in iterations. Every idea lives in its own file in `ideas/`.

- File name: `ideas/NNN_short_name.md` with a 3-digit running number. An iteration of an earlier idea names its
  parent: `ideas/NNN_iteration_of_MMM_short_name.md`.
- Every idea file follows `ideas/TEMPLATE.md`.
- **Once an idea file is written, it is never modified, except for its `Evaluation` section.** To refine an idea,
  create a new iteration file instead.
- The `Evaluation` section cites real numbers from `results/log.csv` (commit hash, per-test cost / G/X / score,
  runtime) and gives a verdict: worked / failed / partial, plus lessons learned.
- Failed ideas are reverted in code; the evaluation records the commit hash so the code can be recovered.
- After evaluating an idea, update the ideas index and the best scores in `CONCEPT.md`.

## Agents: working on `src/utvonal.cpp`

The solver is written for agents, not for human readers: terse comments, every design choice tagged `[idea NNN]`
(= `ideas/NNN_*.md`, grep the tag to find the code of an idea and the reason behind it). The file header has the tag
legend, the build line and the section map (`grep -n "^// ----" src/utvonal.cpp`). `[hot]` = inner loop of the search
(about 45% of the time is in `bestInsertImpl<false>`, see idea 267); `[exact]` = must stay equal to the slow reference.

- **Limit:** the file must stay **≤ 100,000 bytes** (judge rule); check with `wc -c` before every commit. Judge build:
  `g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm`, no target pragmas.
- **Decisions = the random stream.** Every `rng` draw (count and order), every `elapsed()` call in a timed loop and every
  `WORK()` placement is part of the behaviour. Changing one changes all runs (and the fixed-work calibration).
- **Run / score:** `tools/run_all.sh [IDEA]` (5 local tests, logs `results/log.csv`), `build/checker IN OUT` (feasibility and
  the judge's cost), `tools/fuzz.sh 40` (robustness). Search changes: seed means with `tools/compare.sh` + `tools/score.py`,
  preferably fixed work (`FW=tools/fw_calib.txt`, or `tools/fw_run.sh` at judge level). Protocol: CONCEPT.md §5.
- **Exactness proof of a speed-up or refactor** (same decisions required):
  1. `-DFIXED_ITERS=n` builds of old and new: MD5 of stdout identical on many instances and `SEED`s;
  2. `-DCHECK_REBUILD -DCHECK_FAST -DCHECK_PRUNE` (with `FIXED_ITERS`) runs exit 0 (incremental state = rebuild,
     fast pricing = slow pricing, pruning never drops the minimum);
  3. comment-only edits: the token stream of `grep -v '#include' f.cpp | g++ -std=c++20 -E -P -DEVAL -xc++ -` is unchanged;
  4. counter-clock builds of old and new (covers the time-based branches, which `FIXED_ITERS` skips): in the EVAL `elapsed()`
     replace the body by `static long long clk = 0; return (double)(++clk) * STEP;` and `rng(12345)` by `rng(SEEDV)`, build
     with `-DEVAL -DSTEP=1e-3 -DSEEDV=5` (also 3e-4 and other seeds); MD5 of stdout identical (idea 267). Valid only if the
     number and order of `elapsed()` calls is unchanged.
- **Non-EVAL modes:** stderr debug (`DBG`), env `SEED`, `INIT=file` (warm start), `WORK_RATE`/`WORK_T0`/`WORK_W` (fixed
  work), `-DNAME=value` for every `#ifndef` parameter. Keep them: the tools depend on them.
- **Judge:** `tools/submit.py` only; ≥ 301 s between submissions; read totals only; never tune on per-test judge results,
  never resubmit unchanged code to fish for a better draw, never contact the organisers.
