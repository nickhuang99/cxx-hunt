#!/usr/bin/env python3
"""Dump the body text of local cppreference filesystem pages (from 'Defined in header')."""
import re, sys
base = "/mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/"
n = 1200
args = sys.argv[1:]
if args and args[0].startswith("--n="):
    n = int(args[0][4:]); args = args[1:]
for a in args:
    t = open(base + a, errors="replace").read()
    t = re.sub(r"<script.*?</script>|<style.*?</style>", " ", t, flags=re.S)
    t = re.sub(r"<[^>]+>", " ", t)
    for x, y in [("&lt;", "<"), ("&gt;", ">"), ("&amp;", "&")]:
        t = t.replace(x, y)
    t = re.sub(r"\s+", " ", t)
    i = t.find("Defined in header")
    if i < 0:
        i = t.find("From cppreference.com")
    body = t[i:] if i >= 0 else t
    print("=====", a, len(body))
    print(body[:n])
