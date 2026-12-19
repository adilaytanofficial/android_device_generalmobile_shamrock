import re,sys
L=open(sys.argv[1],errors='ignore').read().splitlines()
pat=re.compile(r'^\s*(\S+)-(\d+)\s+(?:\(\s*(\d+|-+)\)\s+)?\[(\d+)\].{4,6}\s+([\d.]+): (\S+): (.*)')
vb=[];fl=[]
for l in L:
    m=pat.match(l)
    if not m: continue
    ts=float(m.group(5));en=m.group(6)
    if en=='drm_vblank_event': vb.append(ts)
    elif en=='msm_atomic_flush_commit': fl.append(ts)
# active window: from first flush to last flush
if len(fl)<2: print(sys.argv[2],'no frames'); sys.exit()
a,b=fl[0],fl[-1]
periods=[(x,y) for x,y in zip(vb,vb[1:]) if a<=x and y<=b+0.017]
hit=sum(1 for x,y in periods if any(x<=f<y for f in fl))
print(f"{sys.argv[2]:22s} {hit}/{len(periods)} vsync'te yeni kare = {100*hit/max(1,len(periods)):.0f}%  (~{60*hit/max(1,len(periods)):.0f} fps)")
