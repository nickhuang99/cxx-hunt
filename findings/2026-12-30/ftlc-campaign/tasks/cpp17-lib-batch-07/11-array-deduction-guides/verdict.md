# 11-array-deduction-guides — 支持

**Feature**: Deduction guides (std::array) — P0433R2
**Why introduced**: P0433R2 gave `std::array` the variadic guide `array(T, U...) -> array<T, 1 + sizeof...(U)>` as the standard replacement for `std::experimental::make_array`, with the constraint `(is_same_v<T,U> && ...)` (true for zero U).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array/deduction_guides.html

## 穿透性用例 (case.cpp + probes)
- cppreference page example: `const int x = 10; std::array a{1,2,3,5,x}` → `array<int,5>`
- single element pack `sizeof...(U)==0`; double list; copy deduction candidate
- neg1: `std::array b{1, 2u}` ill-formed (is_same_v must hold) — gcc=clang=ftlc reject
- neg2: `std::array<short> c{3,2,1}` ill-formed (wrong number of template args) — all three reject

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`4d271c7b716a393aded5acf298a2717d` |
| neg1.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |
| neg2.cpp | gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=false out_md5=NA |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — array(T,U...) 推导、单元素包、复制推导候选；两个负例三方均拒
