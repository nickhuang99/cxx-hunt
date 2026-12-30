# 12-vector-deduction-guides — DIFF

**Feature**: Deduction guides (std::vector) — P0433R2
**Why introduced**: P0433R2 gave `std::vector` the iterator-range guide `vector(InputIt, InputIt, Alloc = Alloc()) -> vector<iterator_traits<InputIt>::value_type, Alloc>`; a braced list instead uses the implicitly generated guide from `vector(initializer_list<value_type>, const Allocator&)`, so the element type is the type of the whole list.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- guide (1) iterator range from vector and from list; explicit allocator; homogeneous initializer lists (int, double)
- probe_a: `std::vector v{1, 2.0}` — value_type must be double (widening list-init); ftlc rejects with a narrowing error
- probe_b: `std::vector v{2.0, 1}` — value_type must be int and 2.0 must be diagnosed; ftlc accepts and deduces vector<double>
- negative: `std::vector v{"a", std::string("b")}` — all three reject

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| neg.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |
| probe_a.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| probe_b.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=2 same_out=false out_md5=`d41d8cd98f00b204e9800998ecf8427e` |
| repro_min.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=1 gcc_run=0 clang_run=0 ftlc_run=None same_out=false out_md5=NA |
| repro_min_b.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: DIFF** — case.cpp 混元素花括号 std::vector k{1,2.0} 误报 narrowing(ftlc=1/gcc=clang=0)；probe_b v{2.0,1} ftlc 接受并推 vector<double>(运行 rc=2) 而 gcc=clang=1；区间/allocator/同质列表等正例三方一致；issue-draft + dedup-search.txt 见目录
