# 155 – x86 target pragma (judge probe)

- **Parent:** 082 (O3 / unroll pragma probe), 154 (32-bit route state)
- **Date:** 2026-11-22

## Idea

`#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")` (guarded by `__x86_64__`, so the local ARM build ignores it).
The judge compiles with `-O2` for the x86-64 baseline; the pragma allows VEX code, `tzcnt` / `blsr` for the day
masks and vectorised copies. FMA stays off, so the floating-point results and the decisions are unchanged.

## Why

082 only tried O3 / unrolling (+5% time on the judge). A CPU target was never measured.

## Expected effect

0–3% less judge time; one probe against `bc0ce8d` (same decisions, `FIXED_ITERS` 8000).

## Implementation notes

Probe `d42dea0`. Cannot be compiled locally for x86 (the ARM `g++` rejects the target), so the guard is required.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Judge probe** (`d42dea0` against `bc0ce8d`): same cost on all 26 tests (the judge accepts the pragma, the
  CPU has AVX2). Time ratio per test 0.93 (t25) … 1.12 (t22), geometric mean 0.996, faster on 13 of 20.
- **Verdict:** failed (neutral). The hot loops are scalar with dependent loads; the target gives nothing reliable,
  and a CPU-specific build adds risk on the final judge machine. Not adopted.
