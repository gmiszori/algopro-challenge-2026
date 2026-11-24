# 188 – Dispatcher-style escape moves (drop one car, layer ruins, splitting)

- **Parent:** 159 (urban many-window analysis), 050 / 125 (fleet minimisation), 131 (decomposition)
- **Date:** 2026-11-24

## Idea

The user asked: how would you replace a badly chosen car's customers by hand when small swaps no longer help? Given to a separate investigation (own code under build/handplan/, baseline =
the code of 187 (`0853364`), same decisions as `4a079ad`). Candidates: drop a full-size car chosen by greedy repair cost, followed by a short trial with the fleet capped at R − 1 and a rollback (at
70% of the search: P variants, at 40% in place of the fleet minimisation's choice: F1); layer ruins (all rare or all frequent customers of 1–3 neighbouring cars, R1–R3, R5); splitting a car in two; fresh re-solve of the urban
car group.

## Why

The overload is the grouping (159); the fleet minimisation's lowest-relative-load rule picks the overflow cars on this type, not the full-size ones.

## Expected effect

Unknown; a method change on tests 20 / 22 (about 0.5 points each).

## Implementation notes

Screens: fixed work at judge level (rates of `tools/fw_calib_179.txt`), gen2 + gen7, development seeds 601–603, fresh seeds 701–706, bar fixed in advance: pooled t ≤ −2 on the
fresh seeds and no instance worse with t ≥ 2. 24 variants built, 22 screened on the development seeds, 6 on the fresh ones.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none; prototypes in build/handplan/ (not tracked; `p5.patch` against the baseline, 102,794 bytes: over the source limit).
- **Development seeds (601–603, 42 runs):** best F1 −0.230% (t −3.4), FP (F1 + P5) −0.262% (t −3.1), R3 −0.291% (t −2.0), P5 −0.147% (t −2.2); other P / D / L variants −0.04 to −0.13%.
- **Fresh seeds 701–706 (84 runs):** F1 −0.022% (t −0.4), FP −0.002% (t −0.0; r16 +0.42%, u20a +0.19% worse with t ≥ 2), R3 −0.006% (t −0.1), R5 +0.206% (t +2.0), H1 −0.016% (t −0.9), P5 −0.050% (se 0.024, t −2.10, no
  instance worse). The numbers were recomputed from the raw files.
- **P5 replicated on fresh seeds 801–806:** −0.022% (se 0.022, t −1.02; r21 +0.06% t 2.9 and u17a +0.04% t 2.2 worse): the bar is missed. All 12 fresh seeds −0.036% (se 0.016, t −2.24, 168 runs).
- **Findings:** for a given set of customers the rural group re-solves to within 0.03%; a fresh re-solve of the urban group costs 4× and gives about what plain compute gives; the peak load of the cars is at
  the random level, so there is no load profile to level; the choice of the car to drop by repair cost predicts little (only drops with repair cost ≤ 1.6% win on average, mostly on u22a).
- **Verdict:** failed: nothing adopted. P5 would be worth about +0.04 points at most, unconfirmed, and does not fit into 100 KB without trimming.
- **Lessons:** development winners (−0.23%, −0.29%) vanished again on fresh seeds; variants that start early (40% or from the first iteration) inherit a new trajectory and scatter about 2.5× more than late trials.
