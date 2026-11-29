# 266 – Wrap-up: code cleanup, documentation for the offline final

- **Parent:** 178 (code cleanup), 214 (lean route state)
- **Date:** 2026-11-29

## Idea

End of the online round (user, 2026-11-29: "Stop it, lets wrap things up"). Read the whole solver again and make it
easier to read and work with for a human, without changing a single decision:

1. A short header in `src/utvonal.cpp`: the environment variables of the non-EVAL builds and a section map, with a
   pointer to the new `docs/OFFLINE.md`.
2. Dead conditions and aliases: `!orders.empty()` in `solve` (always true: three orders are pushed), the local
   copies `constructEnd` / `searchEnd` of `CONSTRUCT_END` / `SEARCH_END`, the search end of the restart loop computed
   once outside the loop.
3. A named constant `MAX_DAY_STOPS` (250) for the byte slot counters instead of a bare number in `fastSlot`.
4. Comments: the ruin limit and the operator mix in one place each; "up to 3 routes" of the string ruin was stale
   (`STR_ROUTES` is 2 since idea 225); the history in the parameter comments cut to idea numbers.
5. `rebuild`: the `knownTau` skip moved before the unused declaration, with the reason the work is still counted.
6. `tools/`: one-off diagnostics removed (`paired.py`, superseded by `score.py`; `split_days.py`, `assemble_days.py`
   of 039/041; `subinst.py` of 146; recoverable from git); README documents the rest.
7. `docs/OFFLINE.md`: the solver for a reader without AI (pipeline, data structures, insertion, search, build and
   checks, lessons, where a changed task would touch the code).

Kept on purpose (user's decision "same decisions"): every `#ifndef` parameter, the `CHECK_*` modes, `INIT`, the debug
output, the fixed-work counters `WORK()` with their placements (the fixed-work calibration depends on them) and the
unused random draw in `ruin` (the random stream must stay the same).

## Why

The final (2026-12-05) is offline, no AI: the code and the notes must be workable for a person. The judge sees the
last submission, so the repository's code should be exactly the last judged code.

## Expected effect

Byte-identical outputs to `19058fe` (idea 256) in both deterministic modes, on every instance and seed tried:

- `-DFIXED_ITERS=8000`: 210 instances (gen8, gen10–14, gen230, gen237, gen240, gen240k, task) × seeds 5, 6;
- judge-level fixed work (`tools/fw_calib_179.txt` rates): the 100 of them with a calibration line × seeds 7, 8.

Plus: `CHECK_REBUILD`, `CHECK_FAST`, `CHECK_PRUNE` and ASan + UBSan clean; `tools/fuzz.sh 40` all valid; the judge build
compiles without warnings and stays under 100,000 bytes.

## Implementation notes

Reference binaries built from `19058fe` with the same flags; one job per (mode, instance, seed), MD5 of stdout compared
per job. The CHECK and sanitizer builds run with `FIXED_ITERS` 2000 / 1500 on t04, t12, gen12/k16a, gen240k/k16a_k14.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
