# 138 – SISR split string

- **Parent:** 133 (ruin re-tuning)
- **Date:** 2026-11-22

## Idea

In the string ruin, with probability `SPLITSTR_P`, cut a window of len + keep stops around the center and leave
a random block of keep consecutive stops (1 .. 1 + len × `SPLITSTR_K`) in the route, as in SISR's split string.

## Why

The string ruin is 55% of all ruins. A split string leaves a partial route segment behind, around which the
recreate can rebuild the neighbourhood differently; it was never tried (blinks 061 and recreate orders 048/090
were).

## Expected effect

−0.1 to −0.3%.

## Implementation notes

Not committed (stage 1 only); the change in the string branch of `ruin()` was:

```cpp
if (SPLITSTR_P > 0 && len >= 2 && urand() < SPLITSTR_P) {
    int keep = 1 + irand(max(1, (int)(len * SPLITSTR_K)));
    int tot = min(m, len + keep);
    keep = tot - len;
    int start = max(0, min(m - tot, pos - irand(tot)));
    int o = irand(tot - keep + 1);
    for (int i = start; i < start + tot; i++)
        if (i < start + o || i >= start + o + keep) take(seq[i]);
    continue;
}
```

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (code above, on top of `10098fb`).
- **Stage 1** (suite, seeds 60–67):

  | `SPLITSTR_P` | `SPLITSTR_K` | Change |
  |---:|---:|---:|
  | 0.3 | 0.5 | −0.03% |
  | 0.5 | 0.5 | +0.00% |
  | 0.5 | 0.25 | +0.08% |
  | 0.8 | 0.5 | +0.08% |

  All within se 0.11–0.14%.
- **Verdict:** failed (no signal).
- **Lessons:** the string shape does not matter; together with 134 and 136, the ruin side is saturated.
