# 08-multiset-deduction-guides — DIFF

**Feature**: Deduction guides (std::multiset) — P0433R2
**Why introduced**: P0433R2 deduction guides for `std::multiset`: (1)-(4) cover iterator ranges and initializer_lists with defaulted Comp/Alloc — the same overload set as `std::set`, and the same 4-parameter call must work.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guides (2)/(1) with and without Comp, duplicates preserved
- guide (1) with BOTH defaulted parameters supplied: `multiset(first, last, comp, alloc)`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| repro_min.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: DIFF** — 前三形态一致；4 参 multiset(It,It,Comp,Alloc) 同样缺 guide，ftlc 推成 multiset<int*,int*,greater<int>>；issue-draft 同 03
