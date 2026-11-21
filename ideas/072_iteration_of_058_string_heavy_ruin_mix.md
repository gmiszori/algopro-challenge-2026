# 072 – String-heavy ruin operator mix

- **Parent:** 058 (and 007, 024)
- **Date:** 2026-11-21

## Idea

Change the fixed probabilities of the four ruin operators from related 0.40 / strings 0.25 / random 0.15 /
whole route 0.20 to related 0.20 / strings 0.55 / random 0 / whole route 0.25 (`R_REL`, `R_STR`, `R_RND`,
cumulative).

## Why

The mix was set in 003/007 at full compute and never tuned; 024 (adaptive weights) failed because the reward
drifted to disruptive ruins, which says nothing about a fixed mix. Strings (consecutive customers of up to 3
nearby routes) are the core of SISR; at the judge's ~0.4–0.5× compute the iterations spent on random ruins
(scattered customers, mostly rejected or neutral) may be better spent on strings.

## Expected effect

Lower mean cost on the big types at judge compute, in particular the grouped/urban ones.

## Implementation notes

Three macros; the defaults 0.40/0.65/0.80 were decision-identical to the old code. Screens at judge level
(fixed-work, `tools/fw_calib_judge.txt`) vs the 067 build, 10 seeds each.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c0589e7`.
- **Results:** (pooled over the 11 screen tests, change of mean cost vs the 067 build)

| Mix (rel / str / rnd / route) | Seeds 16–25 | Seeds 26–35 |
|---|--:|--:|
| .25 / .50 / .05 / .20 (`mstr`) | −0.54% (t −4.4) | −0.41% (t −4.1) |
| .45 / .30 / 0 / .25 (`mnor`) | −0.45% (t −3.4) | |
| .55 / .20 / .05 / .20 (`mrel`) | −0.16% (t −1.1) | |
| .45 / .30 / .15 / .10 (`mrt10`) | −0.19% (t −1.1) | |
| **.20 / .55 / 0 / .25 (`sr25`, chosen)** | **−0.56% (t −4.2)** | **−0.51% (t −4.6)** |
| .10 / .65 / 0 / .25 (`x1`) | −0.69% (t −4.9) | −0.34% (t −3.1), one test t +4.6 |
| .20 / .65 / 0 / .15 (`x3`) | −0.58% (t −4.2) | |
| 0 / .75 / 0 / .25 (`x4`) | | −0.56% (t −5.1), one test t +2.7 |
| .10 / .70 / 0 / .20 (`x5`) | | −0.38% (t −3.4), one test t +5.8 |
| .25 / .55 / 0 / .20 (`s80`) | | −0.46% (t −3.9) |
| .15 / .65 / 0 / .20 (`s65`) | | −0.38% (t −3.7) |
| .25 / .55 / .05 / .15 (`s85`) | | −0.23% (t −2.0) |

  `sr25` over 20 seeds: pooled −0.54% (t −6.2), worst test t +1.6; g22 −1.7%, g20 −0.8%, g19 −0.85% (seeds
  26–35), g14 −0.7%; g07 +0.24%. No-harm: t04, g01 identical, t06 +0.01%, t12 +0.25% over 25 seeds (t 1.6),
  g11 −0.13% over 15 seeds.
- **Follow-up screens on top of 072** (seeds 16–25, judge level, vs `sr25`; all neutral): strings in up to
  2 routes +0.08%, 5 routes +0.11%; related keep probability 0.5 +0.05%; `RUIN_MAX` 60 +0.13%;
  `TEMP_FACTOR` 12 +0.14%, 27 +0.05%; `CAND_ROUTES` 30 identical (never more than 20 distinct candidate routes).
- **Verdict:** worked.
- **Lessons:** random ruins are wasted at judge compute; strings carry the search. The optimum is flat
  (strings 0.5–0.75, related 0–0.25, route 0.15–0.25); mixes with very few related ruins hurt single tests.
