#!/usr/bin/env python3
"""Analyze an access log: per-level counts, top paths by request count, per-(level,path) map.
Pure Python hot loop over 300k lines."""
import sys, collections

def main(path):
    levels = collections.Counter()
    paths = collections.Counter()
    pairs = collections.Counter()
    total = 0
    with open(path, 'r', errors='replace') as f:
        for line in f:
            total += 1
            lb = line.find('[')
            rb = line.find(']', lb)
            if lb < 0 or rb < 0:
                continue
            lv = line[lb+1:rb]
            pi = line.find('path=')
            p = line[pi+5:].strip() if pi >= 0 else ''
            levels[lv] += 1
            paths[p] += 1
            pairs[(lv, p)] += 1
    print(f"lines={total}")
    for k, v in sorted(levels.items()):
        print(f"level {k} {v}")
    print(f"distinct_paths={len(paths)}")
    for p, c in paths.most_common(5):
        print(f"path {c} {p}")
    # a hash-ish checksum over pairs to prevent trivial DCE
    h = 1469598103934665603
    for lv, p in sorted(pairs):
        c = pairs[(lv, p)]
        for ch in (lv + p):
            h = ((h ^ ord(ch)) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
        h = ((h ^ c) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    print(f"fnv={h:016x}")

main(sys.argv[1])
