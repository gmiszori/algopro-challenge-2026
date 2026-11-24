# 195 – One run with one route fewer (N ≤ 700)

- **Parent:** 193 (three runs), 063 / 078 / 096 (route caps), 093 (capped trial)
- **Date:** 2026-11-24

## Idea

In the three runs of 193: run 1 free; run 2 starts from the best so far with one route removed (`fleetMin`, capped at R − 1 routes for the whole run, hot start); run 3 free (c1), capped again from the best (c2), or capped only if
the capped run was the better one, otherwise free (c3). If the removal fails, the run is free from the original start.

## Why

On several small-N instances the cost follows the route count over the seeds (s13c 9 routes +0.3% / 10 routes +4.5% above the best seen, s13b 8 / 9: +1.6 / +4.3, s15a 11 / 12: +0.3 / +1.9), s11b is a counterexample. The caps failed before in
a single long run, where a wrong cap spoils everything; with the best of three it costs only one third of the time.

## Expected effect

−0.1 to −0.3% on types 13 / 15, about 0 on the others; worse than 193 if the capped runs are useless (one free run less).

## Implementation notes

Development set: the 13 instances of 194 and the 20 mid-size instances of gen10 (33), seeds 2001–2006 (198 pairs per variant), fixed work. Rule, fixed before the run: the best variant goes on if mean ≤ −0.08% and t ≤ −2;
confirmation on gen11 (16 instances not used for this idea) with seeds 2101–2120: t ≤ −2, no type (11–15) worse with t ≥ 2. Then checks, fuzz and code size.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/cap.cpp`, `-DCAPV=0…3`; `CAPV` 0 identical to 193; plan `7d2c670`).
- **Development set** (33 instances, seeds 2001–2006, 198 pairs): c1 (run 2 capped) **+0.188%** (t +3.7), c3 (run 3 capped only after a better capped run) +0.277% (t +5.1), c2 (runs 2 and 3 capped) +0.515% (t +8.8). Not one type gains.
- **Verdict:** failed, no confirmation run.
- **Lessons:** the fleet size is a symptom of the grouping (078, 096 again): a run of a third of the time forced to one route less rarely reaches the level of a free run.
