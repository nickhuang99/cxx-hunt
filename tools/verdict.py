import json, glob, os, sys
rows=[]
for p in sorted(glob.glob("/mnt/sda1/gccdev/hunt/bugz/*.json"), key=lambda x:int(os.path.basename(x)[:-5])):
    pid=os.path.basename(p)[:-5]
    try: d=json.load(open(p))
    except Exception: rows.append((pid,"PARSE_ERR","","","")); continue
    bs=d.get("bugs") or []
    if not bs:
        f=d.get("faults") or []
        rows.append((pid,"NO_BUG", "", "", str(f)[:40])); continue
    b=bs[0]
    rows.append((pid,
                 b.get("status",""),
                 b.get("resolution","") or "",
                 b.get("summary","")[:58],
                 ",".join(b.get("keywords",[]))[:38]))
print(f"{'PR':>7} | {'STATUS':<10} | {'RESOLUTION':<10} | KEYWORDS")
print("-"*110)
for r in rows:
    print(f"{r[0]:>7} | {r[1]:<10} | {r[2]:<10} | {r[4]:<38} | {r[3]}")
print()
# 统计
from collections import Counter
c=Counter(r[1] for r in rows)
print("STATUS 分布:", dict(c))
ice=[r for r in rows if "ice-on-valid-code" in (r[4] or "")]
print(f"\n标记 ice-on-valid-code 的: {len(ice)} 个")
for r in ice: print(f"  PR{r[0]}  {r[1]:<10} {r[2]:<10} {r[3]}")
