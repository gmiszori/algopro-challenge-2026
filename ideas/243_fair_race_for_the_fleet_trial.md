# 243 – A fair race decides the fleet-minimisation trial

- **Parent:** 050 / 093 (fleet minimisation and its trial), 241 (race mechanism)
- **Date:** 2026-11-28

## Idea

The release removes a route at `FM_AT` (40%) and keeps the smaller fleet if the 1.5 s trial (× `segScale`) finds a new best against the
best *before* the removal. That comparison is biased towards keeping: the search without the removal would also have improved in that
time. Replace it by a fair race from the same state, for every instance:

- line 1: the release's fleet minimisation and trial (unchanged), for `FMR` of the run;
- line 2: back to the state at `FM_AT`, with its best, and the plain search (no removal) for the same time, on the same temperatures
  (the clock is shifted back as in 241);
- the line with the lower current cost goes on; the best of both is kept; the rest of the schedule is stretched over the remaining
  time. If no route can be removed, there is no race.

## Why

Real t12 (judge test 12, rivals about 0.26% cheaper than our mean): 8× compute does not beat our good runs (25.22–25.30M with 8
routes, 8× 25.24–25.28M), the rivals' level is about our good runs, and the bad runs (25.39–25.40M) end with 7 routes. In them every
trial was "kept" (e.g. seed 5304: 25.55 vs 25.87 before, after which the run ends at 7 routes and 25.39–25.67M). The same trial
logic made 240's squeeze look good ("kept" in every run) while it was not: a trial against the pre-trial best tests almost nothing.

## Expected effect

t12 −0.1 to −0.3% (fewer bad runs); elsewhere within ±0.1% (the losing line's compute is lost, the decision is better). Rule, fixed in
advance:

- **Stage 1:** `FMR` 0.15 and 0.2 against the release, fixed work at judge level, every local suite (gen10–gen13, nestedH_1–4, y7q1–4,
  t06, t18, t24) seeds 5701–5702 and t12 seeds 5301–5308. The better `FMR` goes on if all pairs pooled are ≤ −0.03% with t ≤ −1.5
  and no suite is worse than +0.3%.
- **Stage 2:** fresh seeds 5711–5714 on the same instances (t12 5311–5318). Adopt if pooled ≤ −0.03% with t ≤ −2.0 and no suite worse
  than +0.3% with t ≥ 2.
- **Judge:** head to head, at least 20 + 20 submissions alternating with the release (totals only), release last. The change stays only
  if its mean is at least the release's mean in that series.

## Implementation notes

Scratch build `build/x240/fmr.cpp` (macro `FMR`, 0 = the release, checked identical on t12 seed 5304). The race state
(`raceS`, `raceCost`, `raceBest`, `raceOut`) and the shifted clock are those of 241; the stall reset is off in line 1; an open trial
ends with line 1 (cap lifted).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/fmr.cpp`).
- **Results:** stage 1, fixed work at judge level, 202 pairs (every local suite seeds 5701–5702, t12 seeds 5301–5308), no invalid
  output: `FMR` 0.15 **+0.006%** (se 0.057), `FMR` 0.2 +0.050% (se 0.049). t12 +0.19 / +0.08% (8 seeds), t24 −0.54 / −0.51% (2 seeds),
  nestedH −0.53 / −0.19%, k19 +1.24 / +0.74%, p17 +0.48 / +0.41%, w14 −0.76 / −0.86%; the small converged types ±0.
- **Verdict:** failed at stage 1 (neither variant ≤ −0.03% with t ≤ −1.5).
- **Lessons:** the biased trial costs nothing on average: where the removal is wrong, the search reopens the route after the trial
  anyway, and the race's lost line costs as much as the better decisions gain. t12's bad runs are not caused by the trial.
