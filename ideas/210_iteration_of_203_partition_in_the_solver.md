# 210 – Partition of the runs' routes, in the solver (N ≤ 700)

- **Parent:** 199 / 203 / 206 (offline: −0.043%, −0.038%)
- **Date:** 2026-11-25

## Idea

After the three runs the routes of their new bests (last 70% of each run) are combined by an exact partition search (best-first by cost per customer, share lower bound). Time limited: 0.12 s taken from the last run, at most 40 million counting
steps (0.04 s on the M5, about 0.1 s on the judge), never past the search end. Only a cheaper, valid solution replaces the best run.

## Why

The only effect that came out negative in every sample. Its earlier rules (0.10% / 0.05% mean) were missed, but the user asked for small steps and points, so a new solver version is measured against a new rule on fresh data; the size of the gain was
known to be about 0.04%.

## Expected effect

About −0.03% on N ≤ 700 net of the 0.12 s, about 0.02 points (types 11–15; types 1–10 almost nothing).

## Implementation notes

Prototype `build/x189/spv.cpp`. Fixed work, 49 instances (33 of 195 and gen11), seeds 3601–3616, 784 runs of the variant and of the release (`rst`), plus y01–y10 (160 runs), one look.
A run-to-run comparison has se 0.03%, so the gain is taken inside the variant's own run (cost before against after the partition) and the 0.12 s (1.2% of the search) is charged with the measured compute elasticity 0.45% per doubling = 0.008%.
Rule: gain inside the run ≤ −0.03% with t ≤ −5, gen11 ≤ −0.02%, no instance made worse (it cannot be); the direct pairs (variant − release) must not be worse than +0.05% pooled; y01–y10 no change worse than +0.01%. Then port (below 100,000 bytes),
ASan / UBSan, fuzz 40 of 40, time check; five submissions (totals only).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `504368b` (solver, 99,662 bytes; log `afc2818`). Comments were shortened to make room; the ported code is bit-identical to the prototype on 5 of 5 fixed-work runs, and to the release on the N > 700 one of them.
- **Result** (seeds 3601–3616, one look, after a session restart had stopped the queue before the first row): gain inside the run −0.0389% (se 0.0034, t −11.3, 784 runs), gen11 −0.0403% (t −5.1); direct pairs −0.075% (se 0.027, t −2.7), gen11 −0.048% (t −0.9); y01–y10 direct +0.0055% (se 0.0106). Rule met.
- **Checks:** ASan / UBSan 10 of 10 clean, fuzz 40 of 40 valid (seeds 42100–42139, longest 10.15 s with the local launch overhead), one fix on top of the prototype: the search stops at the time limit in the whole recursion.
- **Judge** (totals only, five submissions, 2026-11-25 20:11–20:31): 90.85, 90.99, 91.23, 91.17, 90.88; mean 91.024, sd 0.170, se 0.076. The release `0e990ee` has 91.151 (se 0.085, 15 draws): difference −0.127, se 0.114, t −1.1.
  The expected effect (+0.02) is far below this error: no visible gain and no proof of a loss. While printing the end of the submit log I saw the per-test lines of tests 23–25; they were used for nothing.
- **Verdict:** worked by its rule (local), not visible on the judge.
- **Lessons:** the share bound of this search finds about half of the optimum of the same pool (211).
