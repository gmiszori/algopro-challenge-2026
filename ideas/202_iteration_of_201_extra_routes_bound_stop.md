# 202 – EXTRA_R 2 and BOUND_STOP 0.2 on new large instances

- **Parent:** 201 (large set near miss: −0.151%, t −1.9)
- **Date:** 2026-11-25

## Idea

Large N: EXTRA_R 1 → 2 and BOUND_STOP 0.1 → 0.2 (the variant L2 of 201), measured on new instances with a new baseline.

## Why

201 just missed its rule, and its baseline was shared by all variants. New instances and seeds, with the baseline drawn again, say if the gain is real.

## Expected effect

−0.05% or less (the stage 2 gain is probably inflated).

## Implementation notes

gen12 (20 instances of the types 16–25), seeds 3301–3312, variant L2 against the defaults (240 pairs), fixed work. Rule, fixed before the run: t ≤ −2 pooled, mean ≤ −0.08% and no type worse with t ≥ 2.
201 failed its own rule, so passing here does **not** lead to adoption: it is evidence for the user's decision.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/knob.cpp`, plan `497891b`).
- **gen12** (20 new instances, seeds 3301–3312, 240 pairs): **+0.024%** (se 0.093, t +0.3); best type k17 −0.61 (t −1.6), worst k19 +0.39 (t +0.6).
- **Verdict:** failed; the near miss of 201 was noise (shared baseline). Nothing to decide for the user.
- **Lessons:** stage gates with a shared baseline overstate; a fresh baseline on new instances settles it in 8 minutes.
