# 18-multimap-deduction-guides — DIFF

**Feature**: Deduction guides (std::multimap) — P0433R2
**Why introduced**: P0433R2 deduction guides for `std::multimap`: (1)-(4) deduce key/value types from an iterator range or from `std::initializer_list<std::pair<Key,T>>`, with defaulted Comp/Alloc — including the 4-argument form.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guides (1)-(4): iterator range, initializer_list pair, explicit allocator variants
- guide (1) with BOTH defaulted parameters supplied: `multimap(first, last, comp, alloc)`

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| repro_min.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: DIFF** — 四种 guide 一致；4 参 multimap(It,It,Comp,Alloc) 推断成 multimap<pair*,pair*,greater<int>>，gcc/clang 正确得 multimap<int,string,greater<int>,allocator<pair<const int,string>>>；issue-draft 同 03
