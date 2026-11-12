#!/usr/bin/env python3
"""Per-phase frame time breakdown from `dumpsys gfxinfo <pkg> framestats` (read from stdin or file)."""
import sys

data = (open(sys.argv[1]) if len(sys.argv) > 1 else sys.stdin).read().split("---PROFILEDATA---")
if len(data) < 3:
    sys.exit("no framestats")
lines = data[1].strip().split("\n")
col = {n: k for k, n in enumerate(lines[0].split(","))}
phases = [("input+anim", "IntendedVsync", "PerformTraversalsStart"),
          ("traversal+record", "PerformTraversalsStart", "DrawStart"),
          ("draw->sync", "DrawStart", "SyncStart"),
          ("sync->issue", "SyncStart", "IssueDrawCommandsStart"),
          ("issue cmds (CPU)", "IssueDrawCommandsStart", "SwapBuffers"),
          ("swap->done", "SwapBuffers", "FrameCompleted")]
frames = []
for l in lines[1:]:
    r = l.split(",")
    try:
        if int(r[col["Flags"]]) != 0:
            continue
        f = {n: int(r[k]) for n, k in col.items() if n != "Flags" and r[k].lstrip("-").isdigit()}
        frames.append(f)
    except (ValueError, IndexError):
        pass
tot = lambda f: (f["FrameCompleted"] - f["IntendedVsync"]) / 1e6
jank = [f for f in frames if tot(f) > 16.7]
print(f"frames={len(frames)} janky(>16.7ms)={len(jank)} ({100*len(jank)/max(1,len(frames)):.0f}%)")
for name, group in (("all", frames), ("janky", jank)):
    if not group:
        continue
    print(f"-- mean ms per phase, {name} frames (n={len(group)})")
    for pn, a, b in phases:
        v = [(f[b] - f[a]) / 1e6 for f in group if a in f and b in f]
        print(f"   {pn:18s} {sum(v)/len(v):6.1f}")
    print(f"   {'TOTAL':18s} {sum(tot(f) for f in group)/len(group):6.1f}")
