#!/usr/bin/env python3
"""Fit the fixed-work weights (idea 057) from timed runs of a non-EVAL build.
Usage: python3 tools/fw_fit.py DIR [--weights w0,...,w5]
DIR holds <test>.<seed>.err files (stderr of timed runs). Fits search time = sum_i w_i * count_i (non-negative
least squares on relative errors) unless --weights is given, prints the per-run fit error, and writes
DIR/calib.txt: one line per test 'test t0 rate' (t0 = mean read time, rate = mean weighted work per second)."""
import sys, os, re, glob, collections
import numpy as np
d = sys.argv[1]
W = None
if '--weights' in sys.argv:
    W = np.array([float(x) for x in sys.argv[sys.argv.index('--weights') + 1].split(',')])
rows = []
for f in sorted(glob.glob(os.path.join(d, '*.err'))):
    txt = open(f).read()
    m1 = re.search(r'\(read ([0-9.]+)s\)', txt); m2 = re.search(r'time=([0-9.]+)s', txt)
    m3 = re.search(r'work: calls (\d+) pos (\d+) fast (\d+) prop (\d+) sim (\d+) copy (\d+)', txt)
    if not (m1 and m2 and m3): print('skip', f); continue
    name = os.path.basename(f).rsplit('.', 2)[0]
    rows.append((name, float(m1.group(1)), float(m2.group(1)), np.array([float(x) for x in m3.groups()])))
X = np.array([r[3] for r in rows]); y = np.array([r[2] - r[1] for r in rows])
if W is None:
    # NNLS on relative error (rows scaled by 1/y), by active-set elimination
    A = X / y[:, None]; b = np.ones(len(y)); act = list(range(X.shape[1]))
    while True:
        w, *_ = np.linalg.lstsq(A[:, act], b, rcond=None)
        if (w >= 0).all(): break
        act.pop(int(np.argmin(w)))
    W = np.zeros(X.shape[1]); W[act] = w
    scale = W[W > 0].min(); W = W / scale  # weights relative to the smallest positive one
print('weights', ','.join('%.4g' % x for x in W))
pred = X @ W
rate_all = pred / y
for (name, t0, t1, _), r in zip(rows, rate_all):
    print('%-28s read %.2f search %.2f rate %.4g (%.0f%% of median)' % (name, t0, t1 - t0, r, 100 * r / np.median(rate_all)))
print('rate spread (max/min over tests): %.2f' % (rate_all.max() / rate_all.min()))
by = collections.defaultdict(list)
for (name, t0, t1, _), r in zip(rows, rate_all): by[name].append((t0, r))
with open(os.path.join(d, 'calib.txt'), 'w') as f:
    f.write('# weights %s\n' % ','.join('%.6g' % x for x in W))
    for name in sorted(by):
        t0 = np.mean([a for a, _ in by[name]]); r = np.mean([b for _, b in by[name]])
        f.write('%s %.4f %.6g\n' % (name, t0, r))
print('wrote', os.path.join(d, 'calib.txt'))
