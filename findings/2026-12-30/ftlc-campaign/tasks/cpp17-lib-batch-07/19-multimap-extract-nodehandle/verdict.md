# 19-multimap-extract-nodehandle — 支持

**Feature**: extract (std::multimap, second row of the same page) — P0083R3
**Why introduced**: Second table row for the page: node-handle transfer between a multimap and a map — a map target with the same key hands the node back, a multimap target accepts it.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/extract.html

## 穿透性用例 (case.cpp + probes)
- `extract(begin())`, mutate key + mapped via `nh.key()`/`nh.mapped()`
- insert into a `std::map` that owns the key: `inserted=false`, node still owns key 2 / mapped "B"
- then insert that node into an empty multimap → accepted, iterator usable

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`369f21a3b17df29fd8fdf331e5f9ffcd` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 节点取出/改键值、map 冲突回退、转投 multimap；三方 md5 一致
