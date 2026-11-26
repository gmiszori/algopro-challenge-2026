# 234 – Two runs also above N 1000

- **Parent:** 225 (two runs for 700 < N ≤ 1000), 233 (t24 seed spread 2.5%, not the route count)
- **Date:** 2026-11-26

## Idea

`RESTART_N2` 1000 → 1500: instances above N 1000 also run two searches of half the time from the same start, the better is written.

## Why

The spread between seeds is large on the big instances (t24: 208.3–213.5M over 12 seeds at full work; 101 judge draws 206.6–225.0M) and
it is the basin, not the fleet (233). Best of two halves: the half compute costs about +0.4–0.5% (144: 2× = −0.5%), the minimum of two draws
gains about 0.56 sd. Never measured above N 1000 (208/209 covered 700–1000 only).

## Expected effect

Around 0 ± 0.3% on N > 1000; about 25% chance to pass.

## Implementation notes

Parameter only (`-DRESTART_N2=1500`), binary `build/x228/r2`. Base runs: those of 228/229 (`build/x228/base`, same decisions as the release).

**Rule (fixed in advance).** Stage 1: the 10 gen12 instances with N > 1000 (types 21–25), seeds 2281–2286 against the existing base runs (60
pairs): on if the mean is at most −0.15% with t <= −2.0. Stage 2, fresh: the 6 gen230 instances with N > 1000 (h22, h24, h25) plus t24, seeds
2341–2346, base and variant (42 pairs): adopt if the mean is at most −0.10% with t <= −1.5 and no type worse with t >= 2.5, no invalid output.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (parameter build `-DRESTART_N2=1500` of `31956e9`'s code).
- **Results:** stage 1, fixed work at judge level, 10 gen12 instances with N > 1000, seeds 2281–2286, 60 pairs, no invalid output:
  mean +0.034%, se 0.133, t +0.25. Per type: 21 +0.41% (t +2.0), 22 −0.12%, 23 −0.45% (t −1.5), 24 −0.42% (t −1.5), 25 +0.75% (t +2.1).
- **Verdict:** failed (stage 1 misses; stage 2 not run).
- **Lessons:** best of two halves is a wash above N 1000, as 208/209 found below: what the minimum gains, the halved compute loses. The rural
  types 23/24 lean towards two runs and 21/25 against; a gate by type would be fitted to 12 pairs per type.
