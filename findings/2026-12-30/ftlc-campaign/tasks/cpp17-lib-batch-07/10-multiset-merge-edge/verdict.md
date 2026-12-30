# 10-multiset-merge-edge — 支持

**Feature**: merge (std::multiset, second row of the same page) — P0083R3
**Why introduced**: Second table row for the same page: multiset merge never collides, pointers stay valid, and set sources transfer all their unique keys.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/merge.html

## 穿透性用例 (case.cpp + probes)
- multiset→multiset merge: all nodes move, a node pointer stays valid
- boundary: `std::set` source into a multiset target
- boundary: empty multiset source leaves the target untouched

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`c4c39493dd0153915240d405f8db0171` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 指针稳定、set 源、空源三种边界；三方 md5 一致
