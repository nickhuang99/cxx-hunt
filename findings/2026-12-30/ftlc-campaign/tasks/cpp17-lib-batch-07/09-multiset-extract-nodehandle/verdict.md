# 09-multiset-extract-nodehandle — 支持

**Feature**: extract (std::multiset, second row of the same page) — P0083R3
**Why introduced**: Second table row for the page: node-handle ownership across containers for a duplicate-key container — multiset::insert(node) yields an iterator, a set target hands a duplicate node back.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/extract.html

## 穿透性用例 (case.cpp + probes)
- extract one of two equal 1s; mutate to 5; insert into a multiset that already has a 5 (duplicate accepted)
- a multiset node inserted into a std::set: duplicate key, `inserted=false`, node returned intact
- `extract(begin())` on a triple-duplicate multiset

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`e9b09e15e7a4d5cdb7168caeac2e3f57` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 重复键跨容器转移、set 目标回退、iterator 取节点；三方 md5 一致
