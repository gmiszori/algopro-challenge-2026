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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
