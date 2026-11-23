# 170 – Fair fleet trial and cooling after an undone trial

- **Parent:** 093 (capped fleet trial), 050
- **Date:** 2026-11-23

## Idea

- **B** (`FMX` 1): when the fleet trial is undone, spread the remaining cooling over the remaining time.
- **A** (`FMX` 2): replace the test "new best within 1.5 s" by a comparison: from the same state and at the same
  temperatures run 0.8 s without and 0.8 s with the removal, keep the side with the lower cost.
- **Off** (`FM_AT` 0): no fleet minimisation, as a control.

## Why

Diagnosis (13 instances × seeds 1–4, judge-level work): the trial is kept in 47 of 52 runs. The best falls by 1–3%
between 40% and 60% of the run from cooling alone, so a new best says little about the removal. In the 5 undone runs
(v191 4, r21 1) the old solution continues at the temperature of 60%, about a quarter of the one it was saved at.

## Expected effect

Better decisions on the grouped type, no loss elsewhere; −0.1 to −0.3% pooled.

## Implementation notes

Patched copy build/x170/fm.cpp (not committed): `fBase` / `tBase` for the cooling, `lost` for the control's time.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted.
- **Screen** (judge-level fixed work, 13 instances × seeds 21–26, against the release 167, positive = worse):
  B +0.005% (se 0.015), A +0.048% (se 0.142), Off +0.177% (se 0.086, t 2.1; x19a +1.25%, v191 +0.82%).
- **Verdict:** failed (the flaw is real and has no measurable cost).
- **Lessons:** the route cap is lifted after the trial, so the search corrects a wrong decision by itself. Fleet
  minimisation as a whole still helps, on the grouped type.
