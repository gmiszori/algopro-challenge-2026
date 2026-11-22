# 148 – Return-time slack key

- **Parent:** 055 (slack-aware insertion key), 144 (waiting is 42–46% of the route time on the urban type)
- **Date:** 2026-11-22

## Idea

The insertion key of 055 adds `LAM_F` × the added **no-wait** duration on days where the distance cost is
flat. `SLACK_MODE` 1 prices the increase of the day's **return time** instead (waiting absorbed or created
included), so an insertion that fills a waiting gap costs no route time. Also re-tuned `SLACK_F` under 139.

## Why

On the urban types the duration limit binds (duration/M 0.90–0.93) while 45% of the route time is waiting;
filling the gaps is what fits more stops into a car-day.

## Expected effect

−0.1 to −0.3% on the urban types.

## Implementation notes

In `fastSlot`: `extra = LAM_F · max(0, ret − r.ret[q])` for `SLACK_MODE` 1.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (code reverted, on `9083241`).
- **Stage 1** (seeds 60–67):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | Mode 1, `SLACK_F` 1 | +0.02% | −0.20% (all 6 ≤ 0) |
  | Mode 1, `SLACK_F` 0.5 | +0.03% | −0.02% |
  | Mode 1, `SLACK_F` 2 | +0.13% | −0.23% |
  | Mode 0, `SLACK_F` 0.5 | +0.05% | −0.06% |
  | Mode 0, `SLACK_F` 2 | +0.11% | −0.21% |

  r22 (the test 22 proxy) +0.67 / +1.04% with mode 1; t24 −0.62 / −0.86% (t −2.7).
- **Stage 2** (mode 1, seeds 70–81): suite +0.01%, gen7 +0.07%, t24 −0.15%, r22 −0.02%.
- **Verdict:** failed.
- **Lessons:** the insertion key's time price is not what limits the urban car-days.
