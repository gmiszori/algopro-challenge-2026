# 016 – Code review and cleanup

- **Parent:** 015
- **Date:** 2026-11-20

## Idea

Remove the dead code of failed or superseded ideas from `src/utvonal.cpp` and simplify what is left, without
changing a single decision of the solver:

- `GRAN` (012, granular insertion): the macro, the `nearMark` parameter of `bestInsertImpl` /
  `bestInsertInRoute`, the `clsOk` class marks and the `nearMark` set-up in `reinsert`.
- `REGRET_P` (013, regret insertion): `RegretEntry`, `RegretRow`, `rowTop2`, `regretEntry`, `regretRow`,
  `regretUpdate`, `regretRecreate`, `CHECK_REGRET`, the `stampMark` branch of `candRoutes` (only the
  `legacyMark` behaviour of `reinsert` stays; `candRoutes` loses its `legacy` parameter).
- `BIG_ROUTE_P` (009): the macro. **Careful:** `size <= ROUTE_REMOVE_MAX || urand() < BIG_ROUTE_P` draws a
  random number whenever the chosen route is big, so the draw must stay (with a comment) to keep the random
  stream and therefore the decisions identical.
- `RUIN_DIV` (008): the ruin cap is `min(N, RUIN_MAX)`.
- `MATRIX_LAYOUT` 0 and 2 (015): only the interleaved `{d, t}` matrix stays; `dist`, `ttime`, `pos`,
  `hilbertIndex`, `spatialOrder` and the coordinate vectors go (the coordinates are read and discarded).
- Comments that describe removed code (GRAN in the `bestInsertImpl` header, the layout list, the regret
  section header) are rewritten.

Kept: `FIXED_ITERS`, `SLOW`, `CHECK_FAST`, `CHECK_PRUNE`, `CHECK_REBUILD`, the tuning macros the search uses
(`TEMP_FACTOR`, `TEMP_END`, `RUIN_MAX`, `CAND_ROUTES`, `ROUTE_REMOVE_MAX`, `CONSTRUCT_END`) and the
quirky never-cleared candidate marks of `reinsert` (013's lesson: harmless, kept for identity).

Second, separate step (not decision-identical, therefore its own commit): read P₀/P₁ as `double` (`strtod`)
instead of `float`, as the organisers' correction says the judge does, in `src/utvonal.cpp` and in
`tools/checker.cpp` (whose main X then is the judge's value). This closes the open to-do of section 8.

## Why

The final round is offline and without AI: the code must be readable by hand. ~400 of 1592 lines are dead
paths behind switched-off macros, which also make the hot function `bestInsertImpl` harder to read and to
change for the next ideas (route-assignment moves will touch `reinsert` and the ruin).

## Expected effect

- Step 1: stdout of `-DFIXED_ITERS=3000` builds byte-identical to `9aad334` on t04, t06, t12, t18, t24, seeds
  1–3; FIXED_ITERS user time equal or lower (t24, t18); file ~1200 lines.
- Step 2: costs change by at most a few units per test (float vs double P was ≤ 2 units on 2.7·10⁹, idea 001);
  all outputs feasible; the checker's main X equals its former "X with double P" value.

## Implementation notes

Done by the main chat (mostly deletions; the whole file was already in its context).
Verification: build `-DFIXED_ITERS=3000` from `9aad334` and from the cleaned file, run both with `SEED=1..3` on
the 5 tests, `cmp` the outputs; compare `user` times of the t18/t24 runs; build the `CHECK_FAST`,
`CHECK_PRUNE` and `CHECK_REBUILD` variants to make sure they still compile and pass on t06 and t24.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
