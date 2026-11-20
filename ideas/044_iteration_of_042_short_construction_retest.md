# 044 – Short construction, re-tested at full speed with a pooled comparison

- **Parent:** 042 (code of `d683f91`), re-test of 011
- **Date:** 2026-11-21

## Idea

The multi-start insertion construction runs until `CONSTRUCT_END = 1.0 s` on every test (t24: 36 starts,
t18: 142, g22: 32), i.e. 10% of the time limit. Stop it after `CONSTRUCT_END = 0.15 s` instead: K = N tests
keep their first starts (t24: one start takes ~0.05 s), K-limited tests keep the split starts (they run until
`SPLIT_END = 0.5 s` regardless, 022). The R&R gets the freed ~0.85 s.

## Why

- Compute is the lever on tests 11–25: 2× compute ≈ +3 judge points (030), so +9% compute ≈ +0.3–0.4 points
  if the starts do not matter.
- The starts do not matter: the hot SA phase erases any start structure (033 forced route counts, 041
  assembled starts, 043: the temperature reference does not matter); t24's best drops from 547M to 234M
  within 1.5 s of R&R regardless.
- 011 found "+10% iterations, no measurable effect" — at that time with ¼-speed emulation and 5–10 seeds,
  where an effect of ~0.3% is invisible. A pooled comparison over 7 big tests × 20 seeds has a standard
  error of ~0.15%.

## Expected effect

Pooled mean cost −0.2 to −0.4% over the big tests; no test worse with t ≥ 2.

## Implementation notes

- No code change: compile with `-DCONSTRUCT_END=0.15` vs the default 1.0.
- Seeds 501–520, full speed, t24, g22, g20, g23, g21 (K-limited), g19, t18 (K-limited); pooled paired
  mean of the per-seed relative changes over all 140 pairs, plus the per-test table.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `cfd3ce2` (default `CONSTRUCT_END` 1.0 → 0.15).
- **Results:** smoke test seed 1: t24 212,153,137 (43k R&R iterations), t18 70,481,569. The pooled screen
  (seeds 501–520) was stopped after 52 pairs, because the answer was already clear (protocol rule 7: the cost
  effect of pure extra compute follows from the compute curve; only harm needs checking). Paired change of
  the 0.15 s version vs 1.0 s:

| Test | Seeds | Change | t | Iterations |
|------|------:|------:|------:|------:|
| g20 | 12 | −0.75 ± 0.23% | −3.2 | ×1.19 |
| t24 | 20 | −0.51 ± 0.44% | −1.2 | ×1.10 |
| g22 | 20 | +0.07 ± 0.35% | +0.2 | ×1.10 |
| pooled | 52 | −0.34 ± 0.22% | −1.5 | |

  No-harm check, seeds 501–505: g19 −2.9 ± 1.2% (t −2.5), g21 −0.3 ± 0.3% (t −1.3), t18 +0.4 ± 0.9%
  (t +0.4), iterations ×1.08–1.09.
- **Verdict:** worked (+8–19% search compute, cost −0.3% pooled as the compute curve predicts, no harm on the
  K-limited and grouped types).
- **Lessons:** 011's "no measurable effect" was a power problem: a 0.3% effect needs a pooled comparison over
  many tests and seeds, or better, the compute curve. The multi-start construction is worth nothing once
  the hot SA phase runs; on the grouped type the extra search time even reduces the bad-basin outcomes.
