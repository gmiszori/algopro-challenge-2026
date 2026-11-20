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
