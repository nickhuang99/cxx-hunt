#!/usr/bin/env python3
"""Dedup search for a DIFF candidate: 1) local issues snapshot grep 2) GitHub API search (anonymous).
Usage: dedup.py <slug> <query1> [query2 ...]   -> writes to stdout
"""
import json, re, sys, os, subprocess

SNAP = "/home/nick/.gopi/sessions/01a2c69f-8c6a-7471-ac1f-43c27ec1522e/issues_all.json"


def load_snapshot():
    d = json.load(open(SNAP))
    if isinstance(d, dict):
        for k in ("items", "issues", "data"):
            if k in d:
                d = d[k]
                break
        else:
            d = list(d.values())
    return d


def snapshot_search(queries):
    issues = load_snapshot()
    hits = []
    for it in issues:
        if not isinstance(it, dict):
            continue
        text = ((it.get("title") or "") + " " + (it.get("body") or "")).lower()
        for q in queries:
            if q.lower() in text:
                hits.append((it.get("number"), (it.get("title") or "")[:120], q))
    return hits


def gh_search(q):
    url = "https://api.github.com/search/issues?q=" + q.replace(" ", "+").replace('"', "%22")
    try:
        p = subprocess.run(["curl", "-s", "-m", "20", "-H", "Accept: application/vnd.github+json", url],
                           capture_output=True, text=True, timeout=30)
        d = json.loads(p.stdout or "{}")
        return d.get("total_count"), [("#%s %s" % (x.get("number"), (x.get("title") or "")[:100])) for x in d.get("items", [])[:8]]
    except Exception as e:  # noqa
        return None, ["API-ERROR %s" % e]


if __name__ == "__main__":
    qs = sys.argv[1:]
    print("local snapshot (1612 issues, 2026-12-30) hits:")
    hs = snapshot_search(qs)
    for n, t, q in hs[:20]:
        print("  #%s %s   [q=%s]" % (n, t, q))
    if not hs:
        print("  (none)")
    print("github api:")
    for q in qs:
        tot, items = gh_search("repo:rysana-os/ftlc " + q)
        print("  repo:rysana-os/ftlc %s -> total %s" % (q, tot))
        for it in items:
            print("     " + it)
