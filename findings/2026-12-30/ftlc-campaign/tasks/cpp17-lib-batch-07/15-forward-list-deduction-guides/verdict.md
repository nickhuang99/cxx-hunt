# 15-forward-list-deduction-guides — 支持

**Feature**: Deduction guides (std::forward_list) — P0433R2
**Why introduced**: P0433R2 guide for `std::forward_list`: iterator-range deduction with a defaulted Allocator, plus the copy deduction candidate.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/forward_list/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guide (1) iterator range from a vector; with explicit allocator
- copy deduction candidate from `std::forward_list<double>`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`f9a50ab42d954b39ff22edcb094b954c` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 迭代器区间 + allocator + 复制候选，三方 md5 一致
