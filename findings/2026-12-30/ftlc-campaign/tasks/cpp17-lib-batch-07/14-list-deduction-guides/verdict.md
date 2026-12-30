# 14-list-deduction-guides — 支持

**Feature**: Deduction guides (std::list) — P0433R2
**Why introduced**: P0433R2 guide for `std::list`: the iterator-range overload with a defaulted Allocator, plus the copy deduction candidate; integral types must not be taken as input iterators.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guide (1) iterator range from a vector; with explicit allocator
- copy deduction candidate from a `std::list<double>`
- negative: `std::list l(1, 2, 3)` — no viable guide/ctor, all three reject

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`f921abe935fb4d4e8bb28ba2e84fd645` |
| neg.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — 迭代器区间 + allocator + 复制候选；负例 list(1,2,3) 三方均拒
