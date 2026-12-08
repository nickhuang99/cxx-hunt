#!/usr/bin/env python3
"""lit-fail-triage.py — 把一份 lit 全量日志里的每个 FAIL 抽成结构化一条，
并从日志正文取「证据行」，拒绝无证据的归类。

用法:
    tools/lit-fail-triage.py <lit-log> [--json <out>]

输出（stdout）:
    1. 每个 FAIL 一行: <suite>::<test> | <首条误导信号> | <证据行号>
    2. 信号直方图
    3. 没有任何信号的 FAIL 显式列出（不许塞进别类）

判据（每条都必须命中日志正文，不允许看用例名猜）:
    tool-version-mismatch  输出里同时出现行号错位型 expected-* 不匹配（Line N vs Line M）
    gcc-install-dir        '-Wgcc-install-dir-libstdcxx' 或 "will prefer GCC installations"
    command-not-found      "command not found" / "not found in"
    glibcxx                "GLIBCXX_3.4.32" / "version `GLIBCXX"
    timeout                "timed out" / "Timeout"
    crash                   "PLEASE submit a bug report" / "Stack dump" / "Segmentation fault"
    no-evidence           以上都无 —— 必须显式暴露
"""
import re
import sys
import json
import collections

SIGNALS = [
    ("gcc-install-dir", re.compile(r"gcc-install-dir-libstdcxx|will prefer GCC installations")),
    ("glibcxx", re.compile(r"GLIBCXX_3\.4\.|version `GLIBCXX")),
    ("command-not-found", re.compile(r"command not found|: not found")),
    ("line-shift", re.compile(r"expected-(error|warning|note|remark)-re\b.*|diagnostics (expected but not seen|seen but not expected)")),
    ("crash", re.compile(r"PLEASE submit a bug report|Stack dump|Segmentation fault|Assertion .* failed")),
    ("timeout", re.compile(r"timed out|Timeout|exceeded max time")),
]

FAIL_RE = re.compile(r"^FAIL: (\S+ :: \S+) \((\d+) of (\d+)\)")
SECT_RE = re.compile(r"^\*{5,} TEST '(.+)' (FAILED|UNRESOLVED|TIMEOUT) \*{5,}$")
MAX_SPAN = 250  # 一个 FAIL 段的证据窗上限，防止相邻段互串


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    log = sys.argv[1]
    lines = open(log, encoding="utf-8", errors="replace").read().splitlines()

    # 建索引: 测试名 -> (起始行, 结束行)
    spans = []
    for i, ln in enumerate(lines):
        m = SECT_RE.match(ln)
        if m:
            spans.append([m.group(1), i, len(lines)])
    for k in range(len(spans) - 1):
        spans[k][2] = min(spans[k + 1][1], spans[k][1] + MAX_SPAN)
    for s in spans:
        s[2] = min(s[2], s[1] + MAX_SPAN)
    by_test = {s[0]: (s[1], s[2]) for s in spans}

    fails, histogram = [], collections.Counter()
    no_ev = []
    for i, ln in enumerate(lines):
        m = FAIL_RE.match(ln)
        if not m:
            continue
        test = m.group(1)
        label = test.split(" :: ", 1)[1]
        s, e = by_test.get(label, (i, min(i + 400, len(lines))))
        body = lines[s:e]

        hits = collections.OrderedDict()
        for name, rx in SIGNALS:
            for j, b in enumerate(body):
                if rx.search(b):
                    hits.setdefault(name, (s + j + 1, b.strip()[:200]))
                    break
        sig = "|".join(hits) if hits else "no-evidence"
        histogram.update(hits.keys() if hits else ["no-evidence"])
        rec = {
            "test": test,
            "fail_line": i + 1,
            "signals": {k: {"line": v[0], "text": v[1]} for k, v in hits.items()},
            "verdict_key": sig,
        }
        fails.append(rec)
        if not hits:
            no_ev.append(test)

    print(f"# FAIL total: {len(fails)}")
    print()
    print("## 每个 FAIL 的分类与证据行")
    for f in fails:
        sig = f["verdict_key"]
        first = next(iter(f["signals"].values()), None)
        ev = f"L{first['line']}: {first['text']}" if first else "(无任何信号)"
        print(f"{f['test']}\t{sig}\t{ev}")
    print()
    print("## 信号直方图")
    for k, v in histogram.most_common():
        print(f"{k}\t{v}")
    print()
    print(f"## 无证据 FAIL: {len(no_ev)}")
    for t in no_ev:
        print(t)

    if "--json" in sys.argv:
        out = sys.argv[sys.argv.index("--json") + 1]
        json.dump({"fails": fails, "histogram": dict(histogram), "no_evidence": no_ev},
                  open(out, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
        print(f"\n(json: {out})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
