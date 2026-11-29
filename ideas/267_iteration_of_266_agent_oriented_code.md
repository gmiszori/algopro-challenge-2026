# 267 – Agent-oriented solver source, exact parser speed-up

- **Parent:** 266 (wrap-up cleanup)
- **Date:** 2026-11-29

## Idea

User, 2026-11-29: "write utvonal.cpp so its the best for agents to work on. Readability for humans dont matter, what
matters that its effective, fast, and agents understand it well." Decisions (user's answers): exact speed-ups allowed
(same decisions per iteration), keep every test mode (`DBG`, `CHECK_*`, `FIXED_ITERS`, fixed work, `SEED`, `INIT`, the
`#ifndef` parameters), keep the idea references but in one greppable form, plus an Agents section in `CLAUDE.md`.

1. **Comments for agents:** every reference becomes a uniform tag `[idea NNN]` (several: `[idea 011] [idea 044]`)
   next to a one-line statement of what the code does; `[hot]` marks the inner loop, `[exact]` the code that must equal
   the slow reference (checked by the `CHECK_*` builds). Header: build line, size limit, test modes, tag legend,
   section map (`// ----` lines). History and prose cut; invariants stated where they bind (e.g. the day order of `total`,
   the random stream).
2. **Exact speed-ups**, profiled first (callgrind, t18): `bestInsertImpl<false>` (with `fastSlot`, `callExcluded` inlined)
   44.7%, `splitStarts` 18%, `readInt` 4%, `insertDay` 3.6%, `simulateDay` 3.2%, `removeMarked` 2.4%; line costs are flat.
   Candidates: (a) a sentinel parser (`buf[bufLen] = 0`, no bounds or `isdigit` checks in `skipSpace` / `readInt`);
   (b) a transposed copy of the matrix for the column reads of `callExcluded` / `fastSlot`.
3. `CLAUDE.md` "Agents" section: limits, what counts as a decision, how to run and score, how to prove exactness.

## Why

Agents read the file in parts and search it; a uniform tag lets them jump from code to the idea file and back, and
terse comments spend fewer tokens. A faster parser gives the search a few more ms on large N (read is ~0.06 s of t24).

## Expected effect

- Same decisions: token stream of the preprocessed EVAL code differs from `eacb789` only in the parser; stdout
  byte-identical to `eacb789` in `FIXED_ITERS` and in counter-clock runs (each `elapsed()` call advances a fixed step,
  so the time-based branches are exercised deterministically) on the 210 instances of idea 266 × 2 seeds × 2 steps.
- `CHECK_REBUILD` / `CHECK_FAST` / `CHECK_PRUNE` clean; judge build compiles; file ≤ 100,000 bytes.
- Speed: t24 read time −0.01 s; no measurable change of the score (a 2% speed-up is noise, CONCEPT §8).

## Implementation notes

Write the new file from the current code with the parser change; prove token identity with a token diff of
`grep -v '#include' f.cpp | g++ -std=c++20 -E -P -DEVAL -xc++ -`. Counter-clock variant: `elapsed()` →
`static long long clk = 0; return (double)(++clk) * STEP;`, `rng(12345)` → `rng(SEEDV)`, built with `-DEVAL`,
STEP ∈ {1e-3, 3e-4}, SEEDV ∈ {5, 6}. Drop (b) if it is not clearly faster.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `46b313e` (reference `eacb789`); docs `cc966b7`, `c74d856`. Tag `online-final` moved to `46b313e` (user).
- **Results:**
  - Token stream (preprocessed EVAL code without `#include`): identical to the reference except `readAll` / `skipSpace` /
    `readInt` (the parser); 97,618 bytes (was 99,752).
  - Counter-clock runs (`-DEVAL`, STEP 1e-3 and 3e-4, seeds 5 and 6): **840 of 840 outputs byte-identical** to `eacb789`
    over the 210 instances of idea 266; no empty output.
  - `FIXED_ITERS` 8000, seeds 5 and 6: **420 of 420 byte-identical**; `FIXED_ITERS` 20000 on t12 / t18 identical
    (`c67e210d…`, `4e304923…`).
  - `CHECK_REBUILD` + `CHECK_FAST` + `CHECK_PRUNE` (`FIXED_ITERS` 2000) on t00, t04, gen10/y01, gen240/nH_32375: exit 0.
  - Parser: read time t24 0.055–0.073 s → 0.044–0.047 s, t18 0.028–0.030 → 0.022–0.025 s. Search loop unchanged.
  - (b) transposed matrix: identical outputs, not faster (FIXED_ITERS 20000 wall means t12 4.70 vs 4.42 s, t18 3.36 vs
    3.02 s, t24 3.93 vs 3.98 s; ±5% noise): dropped, as in idea 031.
  - `tools/run_all.sh 267` (`results/log.csv`, `46b313e`), all feasible, local sum 4.8054 (266: 4.7995, noise):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t04_bekescsaba | 2536421.96 | 0.989583 | 0.969073 | 9.79 |
| t06_budapest | 34285976.45 | 0.979993 | 0.941170 | 9.81 |
| t12_budapest | 25317692.93 | 0.963753 | 0.895153 | 9.77 |
| t18_budapest | 70203018.48 | 1.001381 | 1.000000 | 9.91 |
| t24_kecskemet | 207578362.96 | 1.011666 | 1.000000 | 9.91 |

  - Judge (one submission, totals only): **91.84**, all valid, judge times at most 9.905 s. Same decisions as `eacb789`
    (91.43) and `19058fe` (21 draws, mean 91.439, sd 0.281): the difference is one draw's noise.
- **Verdict:** worked (exact). Same decisions, slightly faster input, agent-oriented source and CLAUDE.md "Agents".
- **Lessons:** the counter-clock build (every `elapsed()` call = a fixed step) checks the time-based branches
  deterministically, which `FIXED_ITERS` skips; use both for exact changes. Do not SIGSTOP a background job's shell to
  free the CPU: the job was killed; run long sweeps detached (`setsid nohup`) and pause only the solver processes.
