# 207 – Noisy insertion (route blinks, cost noise)

- **Parent:** 061 (position blinks), 139 (threshold accepting), 171 (skip losing pairs)
- **Date:** 2026-11-25

## Idea

In the recreate of the main loop: (a) skip each candidate route other than the old one with probability p (0.05 / 0.15 / 0.30), or (b) add uniform noise to the cost of a route's best position, ±z · cost/N (z 0.02 / 0.10) or ±y · temperature
(y 0.01 / 0.05, vanishing with the cooling).

## Why

061 measured position blinks only, before threshold accepting. Skipped routes also save scans (171: losing pairs are 67–82% of the other-route scans), noise is standard in ALNS.

## Expected effect

−0.1% to +0.5%; probability of passing about 10%.

## Implementation notes

Prototype `build/x189/nz.cpp` (macros RB, NZ, NT; all 0 = the released code). Development: 55 instances (33 small, 22 large), seeds 3301–3303, fixed work, 7 variants and the base, 1320 runs.
Rule: per set (N ≤ 700 / larger) the best variant goes on if its mean ≤ −0.08% and t ≤ −2. Confirmation on new seeds and gen11 / gen12 (at least 600 pairs): mean ≤ −0.03%, t ≤ −2.5, no type worse with t ≥ 2.5. Then port, ASan, fuzz, size,
five submissions (totals only).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/nz.cpp`; all macros 0 = released code, checked identical on s13b, s24a, u17a; plan `66a9127`).
- **Development** (seeds 3301–3303, 55 instances, 1320 runs): N ≤ 700 (99 pairs): nz02 −0.025% (se 0.075, t −0.3), the other six +0.01 to +0.12%. Larger (66 pairs): nz02 **−0.233%** (se 0.120, t −1.95), nt05 −0.113%
  (t −1.0), rb05 −0.063% (t −0.5), the other four +0.05 to +0.14%.
- **Rule:** best variant ≤ −0.08% and t ≤ −2: failed on both sets (nz02 on the larger set has t −1.95, a near miss).
- **Check of the near miss** (not part of the rule): on m21a all seven variants beat the base (−0.49 to −1.47%, so the base seeds were unlucky there). Without m21a nz02 is −0.174% (t −1.5), without m21a and s24a–c −0.036% (t −0.3).
- **Verdict:** failed, nothing adopted.
- **Lessons:** route blinks and noise do not help on N ≤ 700; the large-N value comes from two instances.
