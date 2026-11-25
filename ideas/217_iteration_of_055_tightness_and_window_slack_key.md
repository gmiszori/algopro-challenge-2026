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

- **Status:** in progress
