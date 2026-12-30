# 05-set-merge-edge — 支持

**Feature**: merge (std::set, second row of the same page) — P0083R3
**Why introduced**: Second table row for the same page: merge uses the comparison object of *this (not of the source), keeps pointers valid, and transfers nothing when every key collides.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/merge.html

## 穿透性用例 (case.cpp + probes)
- merge uses *this\ its comparator: `set<int,greater<int>>` source into `set<int,less<int>>` target, pointer stays valid
- boundary: every key collides → source untouched
- boundary: empty source leaves the target untouched

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`a96a21c8c16d16f6745e774abf2c7c8a` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 比较器取自目标、指针稳定、全冲突源不动、空源；三方 md5 一致
