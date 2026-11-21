# 061 – Insertion blinks (SISR)

- **Parent:** 055
- **Date:** 2026-11-21

## Idea

In `bestInsertImpl` every insertion position is skipped with probability `BLINK` (SISR uses 0.01), from a
separate xorshift stream so that the main random stream is unchanged.

## Why

Blinks are the recreate's own diversification in SISR (Christiaens & Vanden Berghe); never tried here. They
also save a little work.

## Expected effect

Small gains or neutral at 0.01.

## Implementation notes

The skip comes after the per-day slot counters are advanced, so the following positions stay correct.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
