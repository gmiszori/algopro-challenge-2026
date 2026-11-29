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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:**
- **Lessons:**
