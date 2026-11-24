# 183 – Does more compute still buy points? (diagnostic)

- **Parent:** 144 (compute scaling), 179 (the last speed-up)
- **Date:** 2026-11-24

## Idea

Measure the cost of the current code at 0.77×, 1×, 2× and 4× of today's judge-level work, per instance type, and the seed spread at 1×.

## Why

179 raised the iteration count by about 1.3×, but no gain is visible: local +0.04% (se 0.14), judge −0.01 points (se 0.10), against −0.16% and +0.18
by the curve of 144 (2× = −0.5%), which was measured on 2026-11-22, before 165 / 167 / 177 / 179. If the curve is now flat, the speed ideas
(numbers 2 and 3 of "Next ideas") are not worth doing.

## Expected effect

None (diagnostic). Decision rule fixed in advance: if 2× gives less than −0.25% pooled, the speed ideas are dropped from the list; if it gives
−0.4% or more, the old curve holds and the missing gain of 179 is read as noise; in between: report, no conclusion.

## Implementation notes

No code change. Binary of `4a079ad` (`b.base` of 181), rates of `tools/fw_calib_179.txt` times 0.77 / 1 / 2 / 4 (the rate scales the virtual
clock), gen2 + gen7 (14 instances), fresh seeds 401–406, paired by instance and seed.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
