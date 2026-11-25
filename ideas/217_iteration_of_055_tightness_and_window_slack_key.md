# 217 – Scarcity in the insertion key: tight days and window slack

- **Parent:** 055 (time price in the insertion key)
- **Date:** 2026-11-25

## Idea

055 prices the added no-wait time of an insertion on days within the free allowance, with one price everywhere. The choice of the
position stays exact otherwise (acceptance, best and output on the true cost). New terms of the key only:

- **V1 tight days:** the price is multiplied by c0 + c1 · u, u = no-wait duration of the day with c / M: a slack day is cheap, a
  nearly full day is expensive (0, 2) and (0.5, 1).
- **V2 tight days beyond the allowance:** there (extra 0 until now) the price times 0.5 · max(0, (u − 0.7) / 0.3).
- **V3 window slack:** the lateness is softened: the last H seconds of slack before a deadline cost alpha · w per second, for c
  itself and for the delayed stops. Inserting in front of the stops with a deadline costs, behind them it does not. (alpha, H) =
  (0.05, 1800), (0.2, 1800), (0.1, 3600), (0.3, 900).

## Why

055 gave −0.6% (g17 −3.3%) on the urban types with a morning window. 148 (return-time increase) and 060 (acceptance) failed, but the
position of the insertion relative to the deadlines was never priced. The weak official tests are of these types.

## Expected effect

V3 −0.3% on the urban and grouped types, nothing on the rural ones; V1, V2 about 10% chance.

## Implementation notes

Macros in a copy of `src/utvonal.cpp`; the extra is >= 0, so the pruning bounds stay valid. `callExcluded` uses the V1 factor, not V2
and V3 (a weaker but valid bound).

**Rule (fixed in advance).** Stage 1: fixed work (`tools/fw_calib_179.txt`), small (33) and large (22) development sets, seeds 61 and 62, each
variant against the base (110 pairs, se about 0.1%). A variant goes on if the mean is at most −0.15% with t <= −1.5, after adding its
measured extra time (1% time = 0.006%). At most two go on. Stage 2: gen11, gen12, gen13 and the two sets with seeds 63–66, fresh: mean at most
−0.08%, t <= −2.5, no type clearly worse (t >= 2.5). If nothing passes stage 1, the idea is dropped.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, prototype `build/x189/v217.py` on `33728ac` (knobs off: identical output on q23b).
- **Stage 1** (55 instances, seeds 61 and 62, 110 pairs per variant, 880 runs, no invalid output; `an217.py`), mean against the base:

  | Variant | All | Small (66) | Large (44) |
  |---|---|---|---|
  | V1 (0, 2) | −0.152% (t −2.0) | −0.155% | −0.148% (t −0.9) |
  | V1 (0.5, 1) | −0.156% (t −1.6) | −0.142% | −0.179% (t −1.0) |
  | V2 0.5 | −0.083% (t −1.1) | −0.110% | −0.041% |
  | V3 (0.05, 1800) | −0.096% (t −1.1) | −0.108% | −0.078% |
  | V3 (0.2, 1800) | +0.012% (t +0.1) | −0.024% | +0.066% |
  | V3 (0.1, 3600) | +0.152% (t +1.6) | −0.035% | +0.432% (t +2.6) |
  | V3 (0.3, 900) | −0.128% (t −1.6) | −0.145% | −0.101% |

- **Time** (`FIXED_ITERS` 8000, 8 instances, one measurement, machine under load): V1 x1.010 and x1.015, the copy with the knobs off x1.017.
  Charged: −0.146% and −0.147%; the rule asked −0.15%. Not measured again, stage 2 not run.
- **Caveats:** an interim table was looked at after 571 runs (nothing was changed by it). Not planned: against the mean of the other
  seven builds the base is +0.064% (t +1.0), V1 −0.109% (t −2.1) and −0.114% (t −1.6): part of the gain is the base draw, and the best
  of seven variants is selected.
- **Verdict:** failed (near miss, by 0.004%).
- **Lessons:** a soft deadline (V3) does not help; V1 is the only shape with a sign on both sets. A larger sample of V1 would only
  resolve a near miss: the user's decision.
