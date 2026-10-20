#!/usr/bin/env python3
"""Override keys in a build.prop with values from an overlay prop file."""
import sys

target, overlay = sys.argv[1], sys.argv[2]
over = {}
order = []
for line in open(overlay):
    line = line.strip()
    if not line or line.startswith('#') or '=' not in line:
        continue
    k, v = line.split('=', 1)
    over[k] = v
    order.append(k)

out = []
seen = set()
for line in open(target):
    s = line.strip()
    if s and not s.startswith('#') and '=' in s:
        k = s.split('=', 1)[0]
        if k in over:
            out.append(f"{k}={over[k]}\n")
            seen.add(k)
            continue
    out.append(line)
out.append("\n# shamrock overrides\n")
for k in order:
    if k not in seen:
        out.append(f"{k}={over[k]}\n")
open(target, 'w').writelines(out)
