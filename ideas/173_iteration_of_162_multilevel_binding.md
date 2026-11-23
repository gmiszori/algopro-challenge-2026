# 173 – Multilevel search by binding clusters

- **Parent:** 162 (cluster block move)
- **Date:** 2026-11-23

## Idea

In the first `ML_END` of the search, small clusters of near customers are ruined together, and the followers of a
cluster may only go into the route of their leader (the member with the most active days). Afterwards the binding is
dropped. Clusters: greedy merging of same-tariff pairs, nearest first, at most `ML_S` members and `ML_D` × the median
nearest-neighbour distance, until N / `ML_RATIO` clusters.

## Why

Coarsening the early search was never tried. The basin is fixed in the first 20–25% (065, 108); a follower needs one route
scan instead of 3–5, and its place in the route is searched exactly.

## Expected effect

−0.2 to −0.5% on the compute-bound and grouped types.

## Implementation notes

Patched copy build/x173/ml.cpp (not committed); the ruin size is divided by `ML_RATIO` during the phase. A merged
instance file was rejected: it cannot represent days on which only part of a cluster is active.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted. The baseline `b0` of the copy is the release (checked: identical costs at
  fixed work, t18, t24, v191 × seeds 5, 6).
- **Stage 1** (13 instances × seeds 51–53, against the release): `ML_END` 0.3 −0.159% (se 0.127); 0.5 +0.148% (se 0.208);
  0.3 with `ML_RATIO` 1.3, `ML_S` 2 −0.133% (se 0.113); 0.3 with ratio 3, size 6, distance 5 +0.174% (se 0.184).
- **Stage 2** (seeds 61–66): `ML_END` 0.3 +0.367% (se 0.118, t 3.1). The stage-1 sign was noise.
- **Verdict:** failed.
- **Lessons:** keeping near customers together early does not lead to better basins, as with moving clusters as a
  unit (162).
