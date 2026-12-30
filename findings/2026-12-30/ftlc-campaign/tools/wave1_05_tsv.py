#!/usr/bin/env python3
"""Rebuild batch-result.tsv for lib-051..lib-063 purely from each slug's result.txt (no reruns).
Keeps note column from an existing batch-result.tsv (or verdict note auto) when verdict matches."""
import os, re, glob
HERE = os.path.dirname(os.path.abspath(__file__))
TASKS = os.path.join(os.path.dirname(HERE), "tasks")
rows_by = {}
notes_by = {}
for b in ["lib-%03d" % i for i in range(51, 64)]:
    bd = os.path.join(TASKS, b)
    tsp = os.path.join(bd, "batch-result.tsv")
    if os.path.exists(tsp):
        for line in open(tsp):
            p = line.rstrip("\n").split("\t")
            if len(p) >= 9 and p[0] != "feature_id":
                notes_by[(b, p[1])] = p
    out = []
    for slug in sorted(d for d in os.listdir(bd) if os.path.isdir(os.path.join(bd, d)) and d[:2].isdigit()):
        rp = os.path.join(bd, slug, "result.txt")
        if not os.path.exists(rp):
            continue
        t = open(rp).read()
        m = re.search(r"ftlc_cc=(\d+) gcc_cc=(\d+) clang_cc=(\d+)", t)
        fc, gc, clc = m.group(1), m.group(2), m.group(3)
        md = dict(re.findall(r"md5_(gcc|clang|ftlc)=(\S+)", t))
        v = re.search(r"^verdict=(\S+)", t, re.M).group(1)
        same = "true" if (md.get("gcc") not in (None, "None") and md["gcc"] == md.get("clang") == md.get("ftlc")) else "false"
        prev = notes_by.get((b, slug))
        note = prev[8] if prev and prev[7] == v and prev[8] and not prev[8].startswith(("gcc=","gcc/clang","同编译","run rc","三方")) else ""
        if v == "DIFF" and note and ("known" in note or "新候选" in note or "DIFF" in note):
            pass
        elif not note:
            err = ""
            mm = re.search(r"error[^\n]*", t)
            if mm:
                err = mm.group(0).replace(os.path.join(TASKS, b, slug, ""), "")[:150]
            if v == "支持":
                note = "三方 cc=0 run=0 同输出 md5=%s" % (md.get("gcc") or "")[:12]
            elif v == "拒绝":
                note = "三方同拒 (%s/%s/%s) %s" % (gc, clc, fc, err)
            else:
                note = "gcc_cc=%s clang_cc=%s ftlc_cc=%s %s" % (gc, clc, fc, err)
        paper = prev[2] if prev and prev[0] == f"{b}/{slug}" else "-"
        out.append("\t".join([f"{b}/{slug}", slug, paper or "-", gc, clc, fc, same, v, note]))
    rows_by[b] = out
for b, rows in rows_by.items():
    open(os.path.join(TASKS, b, "batch-result.tsv"), "w").write("\n".join(rows) + "\n")
    from collections import Counter
    print(b, len(rows), Counter(r.split("\t")[7] for r in rows))
