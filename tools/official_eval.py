#!/usr/bin/env python3
"""Cost of an output according to the official task/megjelenito.py (no plotting).

Usage: python3 tools/official_eval.py INPUT OUTPUT
Used to cross-validate tools/checker.cpp."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "task"))
import megjelenito as mj  # noqa: E402

I = mj.read_input(Path(sys.argv[1]))
routes = mj.read_output(Path(sys.argv[2]), I)
ev = mj.evaluate(I, routes)
print(mj.cost_summary(ev))
print(f"OFFICIAL feasible={int(not ev['errors'])} total={ev['total']:.2f} base={ev['base']:.0f} "
      f"km={ev['km']:.2f} pen={ev['pen']:.0f} cars={ev['cars']}")
