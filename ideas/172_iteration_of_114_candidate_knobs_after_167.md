# 172 – Candidate route knobs after 165 / 167

- **Parent:** 114 (extra candidate route), 171
- **Date:** 2026-11-23

## Idea

Re-sweep the number of extra random candidate routes (`EXTRA_R` 0, 1, 2, 3) and the neighbours that give candidates (40,
65), because the home route first (167) has made additional candidates cheaper.

## Why

171 shows that rare wins on other routes matter; the knobs were set before 165 and 167.

## Expected effect

−0.1 to −0.2% with 2 or 3 extra routes.

## Implementation notes

`-DEXTRA_R=n`; a patched copy for the 65 neighbours (candidates only, the ruin keeps 40).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted.
- **Screen** (judge-level fixed work, 13 instances × seeds 41–44, against `EXTRA_R` 1): 0 +0.312% (t 2.2; v191 +3.1%),
  2 −0.079% (se 0.229), 3 +0.140% (se 0.138), 65 neighbours +0.011% (se 0.187).
- **Verdict:** failed (plateau; not followed up on fresh seeds).
- **Lessons:** `EXTRA_R` 1 remains right.
