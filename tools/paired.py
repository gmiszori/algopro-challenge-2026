#!/usr/bin/env python3
# Paired comparison of tools/compare.sh output: per test and pooled, the mean relative cost change of each
# binary vs the base binary over the common seeds (mean ± standard error, t), plus the iteration ratio.
# Usage: python3 tools/paired.py COMPARE_OUTPUT BASE_BIN
import collections
import math
import sys


def stats(xs):
    n = len(xs)
    m = sum(xs) / n
    se = math.sqrt(sum((x - m) ** 2 for x in xs) / (n - 1) / n) if n > 1 else float('nan')
    return n, m, se


def main():
    runs = collections.defaultdict(dict)  # (bin, test) -> seed -> (cost, iters)
    for line in open(sys.argv[1]):
        p = line.split()
        if len(p) < 4 or not p[2].startswith('seed='):
            continue
        kv = dict(x.split('=', 1) for x in p[2:] if '=' in x)
        if not kv.get('cost'):
            continue
        runs[(p[0], p[1])][kv['seed']] = (float(kv['cost']), float(kv.get('iters') or 'nan'))
    base = sys.argv[2]
    bins = sorted({b for b, _ in runs if b != base})
    tests = sorted({t for _, t in runs})
    for b in bins:
        print(f"== {b} vs {base}")
        pooled = []
        for t in tests:
            rb, rn = runs.get((base, t), {}), runs.get((b, t), {})
            seeds = sorted(set(rb) & set(rn))
            if not seeds:
                continue
            d = [100.0 * (rn[s][0] / rb[s][0] - 1) for s in seeds]
            it = sum(rn[s][1] for s in seeds) / max(1e-9, sum(rb[s][1] for s in seeds))
            pooled += d
            n, m, se = stats(d)
            tv = m / se if se and se > 0 else float('nan')
            print(f"  {t:28s} n={n:3d} {m:+6.2f} ± {se:4.2f}%  t={tv:+5.1f}  iters x{it:.2f}")
        if pooled:
            n, m, se = stats(pooled)
            print(f"  {'pooled':28s} n={n:3d} {m:+6.2f} ± {se:4.2f}%  t={m / se if se else float('nan'):+5.1f}")


if __name__ == '__main__':
    main()
