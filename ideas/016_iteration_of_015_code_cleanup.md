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

- **Commit:** step 1 `55256a4` (cleanup, decision-identical), step 2 `bc02d65` (P as double); logged run of
  `bc02d65` (idea `016`).
- **Results:** logged run of `bc02d65` (single seed, noise ±2–3% on the big tests):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 9.96 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 9.97 |
| t06 | 34,538,858.73 | 0.9728 | 0.920649 | 10.14 |
| t12 | 25,890,248.34 | 0.9424 | 0.837068 | 10.14 |
| t18 | 74,383,809.41 | 0.9451 | 0.844172 | 10.14 |
| t24 | 213,531,043.65 | 0.9835 | 0.951207 | 10.14 |

  Step 1: 1592 → 1229 lines. `FIXED_ITERS=3000` stdout byte-identical to `9aad334` on t04, t06, t12, t18, t24,
  seeds 1–3 (15/15 `cmp`). FIXED_ITERS user time (3 alternating repetitions, single copy): t24 15k 4.04–4.08 s →
  4.03–4.09 s, t18 30k 2.79–2.80 s → 2.80–2.82 s (unchanged). `CHECK_FAST` + `CHECK_PRUNE` + `CHECK_REBUILD`
  (1000 iterations): no abort on t06, t12, t24.

  Step 2: with P as double the trajectories diverge (as any change of a cost value does). The checker's X now
  equals `official_eval.py` to the cent on all 6 tests. Sanity run, seeds 56–60, `SLOW=1`, 015 → 016: t06
  34.357M → 34.364M, t12 25.440M → 25.567M, t18 72.389M → 72.223M, t24 216.63M → 215.50M, score sum 3.647 →
  3.652 (noise).

- **Verdict:** worked (cleanup exact and not slower; the float/double to-do is closed).
- **Lessons:**
  - A switched-off probability knob can still consume random numbers (`size <= MAX || urand() < 0`): removing
    such code needs care to stay decision-identical. One unused `urand()` draw is kept for that reason.
  - Structure of local solutions (main-chat analysis of the logged run): t12 (K = 11) uses only **7 routes**
    and t18 (K = 22) only 13, every route runs every day, at 1.5–3× the free allowance (no car-day below
    Dfree/2); mean waiting 3.4 h (t12) / 2.7 h (t18) per car-day; 54 of t18's 371 car-days are
    duration-bound (≥ 95% of M), capacity binds almost never. Seed spread (sd) is ~0.6% on t12, ~1.2% on t18
    and t24, ~0.2% on t06.
