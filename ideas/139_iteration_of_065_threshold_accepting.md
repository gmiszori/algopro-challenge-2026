# 139 – Threshold accepting

- **Parent:** 065 (SA temperature)
- **Date:** 2026-11-22

## Idea

Replace the SA acceptance (threshold `curCost − T·ln u`, random, mean T) by deterministic threshold accepting:
accept a move if the new cost is below `curCost + ACC_C · T`, with the same geometric temperature schedule.
Also tested: record-to-record travel (below `bestCost + ACC_C · T`).

## Why

The fixed car-day fee makes the landscape a set of plateaus and steps. SA draws a fresh random threshold every
iteration: most draws are much smaller than T (median 0.69 T), a few are much larger (5% above 3 T), so it
mixes almost-greedy moves with rare large jumps. A constant threshold accepts every move up to the same height,
which keeps the walk at a steady distance above the current cost. Only late acceptance (112) was tried before.
The early rejection of 130 works unchanged (the threshold is still known before the recreate).

## Expected effect

−0.1 to −0.3%.

## Implementation notes

`ACC` 0 = SA, 1 = threshold accepting, 2 = record-to-record; `ACC_C` the factor. Threshold accepting draws
no random number for the acceptance.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the log entry of run 139.
- **Stage 1** (suite, seeds 60–67, against `10098fb`):

  | Variant | Change | t |
  |---|---:|---:|
  | TA c = 0.5 | −0.03% | −0.3 |
  | TA c = 1 | −0.19% | −1.5 |
  | TA c = 2 | −0.18% | −1.7 |
  | Record-to-record c = 2 | +0.29% | +1.8 |
  | Record-to-record c = 5 | +0.16% | +1.2 |

- **Stage 2** (seeds 70–81):

  | Set | c = 1 | c = 1.5 | c = 2 |
  |---|---:|---:|---:|
  | Suite | −0.13% | −0.12% | −0.24% (t −2.7) |
  | gen7 | −0.18% | −0.29% | −0.38% (t −3.1) |

- **Confirmation** (seeds 90–101):

  | Set | c = 2 | c = 3 | c = 4 |
  |---|---:|---:|---:|
  | Suite | −0.14% (t −1.4) | −0.17% (t −2.0) | −0.13% |
  | Grouped (21) | −0.18% (t −1.7) | −0.08% | +0.17% (t +1.7) |
  | Village | −0.19% (t −1.5) | −0.18% | −0.12% |

- **Verdict:** worked. c = 2: about −0.2% in every set; too high a threshold (c = 4) hurts the grouped type.
- **Lessons:** the acceptance rule itself was never re-examined after 003. A steady threshold beats SA's
  random one on this plateau landscape. Record-to-record (anchored at the best) is worse: it lets the current
  solution drift too far.
