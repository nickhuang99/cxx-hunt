# 03-set-deduction-guides — DIFF

**Feature**: Deduction guides (std::set) — P0433R2
**Why introduced**: P0433R2 supplied the library deduction guides that P0091R3 class template argument deduction needed for the standard containers; for `std::set` guides (1)-(4) cover an iterator range and an initializer_list, each with defaulted Comparator/Allocator.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guides (2) `initializer_list<Key>` with and without Comp
- guide (1) `(InputIt, InputIt)` and `(InputIt, InputIt, Comp)`
- guide (3) `(InputIt, InputIt, Alloc)`
- guide (1) with BOTH defaulted parameters supplied: `set(first, last, comp, alloc)`
- negative: `std::set s{1, 2u}` must fail deduction (gcc=clang=ftlc reject)

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| neg.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |
| repro_min.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: DIFF** — 前三条 guide 一致；第 4 参形态 set(It,It,Comp,Alloc) 不在 ftlc 的 guide 表里 → ftlc 推断 set<int*,int*,greater<int>> 编译失败（gcc/clang 得 set<int,greater<int>,allocator<int>>）；issue-draft + 查重见目录
