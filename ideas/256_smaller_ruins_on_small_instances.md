# 256 – Smaller ruins on small instances

- **Parent:** 225 (`RUIN_MAX` 85), 246 / 247 (`RUIN_MAX` 40 on big instances), 149 (small instances)
- **Date:** 2026-11-28

## Idea

The ruin removes 1 .. min(N, 85) customers. On the small tests 6–10 (N 110–138) that is up to 62–77% of the instance, a mean of
about 40% per move: close to a restart. Use `RUIN_MAX` 40 there (a mean of about 18% of the instance, the share a ruin of 85 has
at N ≈ 230).

## Why

`RUIN_MAX` was tuned on N ≥ 300 suites (133, 181, 182, 225); the small-N tests were never screened. On the test-7 analogs y7q1–4
(N 110, K 10) the three runs of a 1× solve spread by 2.4% (y7q1 seed 1: 24.12M, 24.71M, 24.63M; seed 2 ends at 24.43M), and 8×
compute is 0.2–0.4% cheaper on y7q2 / y7q4: there is room, and a shorter move gives about twice the iterations. Rivals are
ahead on test 7 (about −0.04 points). Tests 1–5 (N ≤ 38) keep the whole-instance ruin.

## Expected effect

K-limited N 110 instances −0.2% or better; small K = N instances unchanged. Rule, fixed in advance:

- **Stage 1:** `-DRUIN_MAX=40` against the release, fixed work at judge level (`CAL=y07` for the y7 family, own lines for
  y06–y10), seeds 8201–8204 on y07, y07d4_1/2, y07d6_1/2, y07d25_1/2, y7k_1.0_normal/real, y7k_8_normal/real, y7q1–4, y7r1–4
  (19 instances, 76 pairs) and y06, y08, y09, y10 (16 pairs). Goes on if the 19 K-limited instances pool to ≤ −0.15% with
  t ≤ −1.5 and the K = N four are not worse than +0.05% pooled.
- **Stage 2:** the rule as code: limit `N < 100 ? min(N, 85) : clamp(lround(0.36 N), 40, 85)` (40 at N 110, 85 from N 236);
  fresh seeds 8211–8218 on the same 23 instances, plus y01–y05 (2 seeds, must be identical in cost) and seeds 8211–8212 on every
  gen11–gen13 instance with N < 236 if there are any. Adopt if the K-limited pairs are ≤ −0.15% with t ≤ −2.0 and the K = N
  ones not worse than +0.05%.
- **Judge:** head to head with the release, at least 20 + 20 alternating submissions (totals only); the release is the last
  submission unless the new mean is at least the release's in that series. Since tests 1–10 are identical on every draw, the
  totals of the new build differ from the release's only on tests 6–10 by a constant plus the big tests' noise.

## Implementation notes

Both uses of `min(N, RUIN_MAX)` (the ruin and the fleet-minimisation repair) read one static `ruinMax` computed after the input
is read. Instances with N ≥ 236 are unchanged (same random stream).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `19058fe` (code), local run logged in `d35968f`.
- **Results (local, fixed work at judge level, no invalid output):**
  - Stage 1 (`-DRUIN_MAX=40`, seeds 8201–8204): 19 K-limited N 110 instances **−0.213%** (se 0.082, t −2.58, 76 pairs);
    y06 / y08–y10 −0.051% (se 0.032, 16 pairs). Largest: y7k_1.0_real −2.23%, y7r4 −0.60%, y07d6_2 −0.25%; worst y07d4_2 +0.16%.
  - Stage 2 (the code, fresh seeds 8211–8218): K-limited **−0.212%** (se 0.058, t −3.68, 152 pairs; instance level t −2.02,
    14 of 19 better; y7k_1.0_real −1.95%, y7r2 −0.54%, y7k_1.0_normal −0.39%, y7r4 −0.34%, worst y7r3 +0.14%); K = N
    −0.043% (se 0.054, 32 pairs; y06 −0.21%). Guard: y01–y05 (2 seeds), z11a and k23a byte-identical in cost to the release.
  - Fuzz `tools/fuzz.sh 40 25600 4`: 39 of 40 valid; f25628 (N 837, K 20) is invalid with the release build too (the
    tight-K case of 250, N outside the changed range).
  - Local tests (`run_all.sh`, judge build): t06 34285294.00 (release 34285307.31), t04 identical; t12 / t18 / t24 (N ≥ 236, unchanged code path) differ by wall-clock noise only.
- **Judge:** head to head 20 + 20 alternating, 2026-11-28 11:14–14:36 UTC, totals only, no errors: 256 **91.473** (se 0.054,
  20 draws) vs release `6619564` 91.419 (se 0.048, 20 draws), difference +0.054 (se about 0.072). By the rule (new mean at least
  the release's) 256 was submitted last (14:41, 90.76); with it 21 draws mean 91.439, sd 0.281, best 92.06 (our best draw so far).
- **Verdict:** worked (adopted): both local stages passed, judge neutral to slightly positive as expected (tests 6–10 are about
  0.5 of the 25 test weights' room); last submission `19058fe`.
- **Lessons:** the ruin limit was tuned on N ≥ 300; on N 110 a smaller limit helps the K-limited instances.
