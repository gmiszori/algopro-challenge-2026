# 022 – Split start only for K-limited instances

- **Parent:** 021
- **Date:** 2026-11-20

## Idea

Keep idea 021's giant tour + optimal split start, but run it only when the number of routes is limited
(`K < N`); for `K = N` the construction stays exactly as before. On top of the current code without 018 and 020
(both reverted: failed / no measurable gain).

## Why

- 021 screening: t18 (K = 22) −2.29% ± 0.61 (t = −3.8), start cost −18%; t12 (K = 11) −0.42% (t = −1.3). On K = N
  instances the split start is never the best start and only costs construction time (g22 +0.5%, g23 +1.0%,
  t = 1.5).
- `K < N` is a property of the input (the statement's second regime, K = max(⌊N/40⌋, 10)), not a test identity:
  allowed by the robustness rule. Judge tests 7, 12, 18, 21 are K-limited; 12, 18 and 21 are among our weakest
  (score 0.867, 0.879, 0.819).

## Expected effect

K = N: decision-identical (checked with `FIXED_ITERS`). K-limited: t18 −1.5% or better, t12 and g21 (K = 35)
not worse, g07 (K = 10) not worse; both speeds.

## Implementation notes

- Cherry-pick `bb55447` onto main after reverting 020 (`ad40408`) and 018 (`c83fab5`); `SPLIT_START` default 1,
  and in `solve()` call `splitStarts()` only `if (K < N)`.
- Check: `FIXED_ITERS=3000` stdout identical to the reverted base on t04, t06, t24 (K = N), seeds 1–3.
- Confirmation (fresh seeds): t12, t18, gen/g21_mixed_scattered_k.in, gen/g07_urban_afternoon_k.in, 20 seeds at
  `SLOW=4` + 10 seeds at `SLOW=1`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `2b6bb46` (on top of the reverts of 020 `ad40408` and 018 `c83fab5`, and the cherry-picked 021
  code `ddf4b21`); logged run `022`; submitted.
- **Results:** logged run of `2b6bb46` (single seed):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 9.97 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 9.97 |
| t06 | 34,284,383.11 | 0.9800 | 0.941302 | 10.33 |
| t12 | 25,254,925.32 | 0.9661 | 0.901844 | 10.33 |
| t18 | 71,304,620.93 | 0.9859 | 0.958325 | 10.33 |
| t24 | 213,119,912.11 | 0.9854 | 0.956722 | 10.33 |

  Sum 4.7273 (best logged so far). Exactness: `FIXED_ITERS=3000`, seeds 1–3: t04, t06, t24 (K = N) byte-identical
  to `bc02d65` (016); `SPLIT_START=0` identical on t04, t06, t12, t24; t12 (K-limited) differs as intended.

  Confirmation (fresh seeds, paired change vs `SPLIT_START=0`, ± se, t):

| Test | `SLOW=4`, seeds 116–135 | `SLOW=1`, seeds 116–125 |
|---|---|---|
| t12 (K = 11) | −0.58% ± 0.37 (−1.6) | −0.13% ± 0.28 (−0.5) |
| t18 (K = 22) | **−2.53% ± 0.67 (−3.8)** | **−1.58% ± 0.59 (−2.7)** |
| g21 (K = 35, N = 1420) | **−2.38% ± 0.34 (−7.1)** | −0.28% ± 0.54 (−0.5) |
| g07 (K = 10, N = 110) | −0.04% ± 0.14 (−0.3) | −0.17% ± 0.06 (−2.7) |

  Judge: **92.15** (`results/judge/`, 91.62 before). Judge 18 (K = 22) 0.879 → 0.928; the K = N tests make the
  same decisions as before and still moved by up to ±0.13 in score (22: 0.706 → 0.839) — judge noise.

- **Verdict:** worked.
- **Lessons:**
  - The start matters when K binds: greedy insertion with few routes leaves the search in a worse basin, and
    the exact split of a sweep tour is a much better start (t18 −2.5%, g21 −2.4% at judge speed).
  - A gate on the input regime (K < N) made the change free of risk for the K = N instances (identical
    decisions), so only 4 K-limited tests needed benchmarking: ~10 min of CPU for the whole confirmation.
  - Possible follow-ups: better giant tours for the split (e.g. the current best solution's routes
    concatenated, re-split = a "re-split" neighbourhood), more tours within the budget.
