# 108 – Early branches, the best continues

- **Parent:** 037
- **Date:** 2026-11-21

## Idea

After the construction, run `BRANCH_B` independent R&R runs over the first `BRANCH_F` of the normal schedule
(same temperatures as a full run), keep the cheapest, and run the rest of the schedule from it in the
remaining time.

## Why

**Diagnosis (village instances).** The real tests have rural villages: t24 has a median rural
nearest-neighbour distance of 0.33 km and clusters of up to 28 customers; t04 shows the same. The generator had
none (2.5 km), so `tools/gen.py --villages 2.8 --city-sd 3500` now makes them. Three instances shaped like
test 19 are in `gen4/v191`–`v193` (808 customers, 34 days, grouped).

**Seed spread.** v192 seeds end 33.2–36.1M, about like our judge spread on test 19 (G/X 0.905–0.972, while
the top three are steady at 0.97–0.985).

| Run on v192 | Result |
|---|---|
| 3× compute | does not narrow the spread |
| 60 s, seed 5 | 33.75M |
| 60 s, seed 1 | 33.29M |
| warm start from the bad solution, 3 seeds | stays bad (36.09 → 35.94M) |
| warm start from the good solution | stays good |

So the basin is fixed in the first ~20%, while the SA cleans up the 108.9M construction. The cost at 20% partly
predicts the final cost.

## Expected effect

Fewer bad basins on v19x; it costs 20–30% of the compute after the branch point.

## Implementation notes

Globals `schedOff`, `schedScale`, `temp0Fix` map the run's clock onto a part of the schedule. Off by default.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch outside the repository).
- **Results:** fixed-work, v191–v193, x19b, x19e, seeds 1–8, change of the mean cost (negative = better):

  | Setting | Pooled | v192 | v193 |
  |---|---:|---:|---:|
  | B 2, F 0.2 | −0.18% (t −0.8) | −1.28% | +0.72% |
  | B 3, F 0.1 | −0.28% (t −1.0) | −1.33% | +1.04% |
  | B 2, F 0.1 | +0.03% | | |
  | B 2, F 0.3 | +0.12% | | |

- **Verdict:** failed (not significant; v193 worse; the compute loss would hit every other type).
- **Lessons:**
  - The cost early in the run is a weak predictor of the basin.
  - A warm start from either basin keeps it: once the structure forms, the SA cannot change it.
