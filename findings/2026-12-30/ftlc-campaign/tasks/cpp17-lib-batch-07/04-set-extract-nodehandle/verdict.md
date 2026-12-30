# 04-set-extract-nodehandle — 支持

**Feature**: extract (std::set, second row of the same page) — P0083R3
**Why introduced**: Second table row for the same cppreference page: the node-handle ownership contract — pointers/references stay valid across extract and insert, and a rejected insert hands the node back.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/extract.html

## 穿透性用例 (case.cpp + probes)
- extract from set A, insert into set B: the element pointer compares equal after the transfer (pointer stability)
- insert(node) into a set that already owns the key: `inserted=false` and `r.node` still owns the element
- extract leaves the container valid; remaining elements sum/iterate unchanged

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`fc0505820e016c61fd53d5a82a927fc2` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 节点所有权/指针稳定性、重复键回退仍持有、剩余迭代器有效；三方 md5 一致
