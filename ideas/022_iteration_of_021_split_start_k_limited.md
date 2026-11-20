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
