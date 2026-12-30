# 01-set-extract — 支持

**Feature**: set::extract — P0083R3
**Why introduced**: P0083R3 (Splicing Maps and Sets) added node handles + `extract()` so a node can be unlinked and re-inserted without copying/moving its value; cppreference calls extract "the only way to take a move-only object out of a set".
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/extract.html

## 穿透性用例 (case.cpp + probes)
- (2) `extract(key)` on a present key returns a non-empty node handle, `nh.value()` mutable, container shrinks
- `insert(node_type&&)` into another set returns `insert_return_type` with `inserted`/`position`
- (1) `extract(iterator)` removes the referenced element
- (2) on a missing key returns an empty node handle, container unchanged
- move-only element type: `extract(begin())` then move out the value (cppreference note example)

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`73b06a7e1c6c2e7dbd0339cbb7b2f892` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — node_type 取出/改键/回插、iterator 重载、缺失键空句柄、move-only 取出，三方 md5 一致
