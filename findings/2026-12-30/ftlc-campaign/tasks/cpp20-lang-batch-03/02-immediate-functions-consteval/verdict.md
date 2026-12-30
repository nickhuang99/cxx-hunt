# 02-immediate-functions-consteval — DIFF

**Feature**: Immediate functions (consteval) (FTM)* — P1073R3
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=false out_md5=NA
neg_addr.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=0 same_out=NA out_md5=NA
neg_runtime.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
min_consteval_addr.cpp: (see result.txt; gcc=clang reject, ftlc accept)
```

## Verdict: DIFF

正例 consteval (sq/默认参数/consteval ctor/成员函数/lambda consteval/数组长度) 三方 cc=0 同 stdout（md5 ba4437…），但 FTM __cpp_consteval ftlc=201811L vs gcc/clang=202211L（known #701，不另报）；负例 neg_runtime 三方同拒；**neg_addr: 对 immediate 函数取地址 gcc/clang 拒 cc=1，ftlc 收 cc=0** → DIFF（min: diff/min_consteval_addr.cpp）。

### DIFF detail
- minimal repro: `min_consteval_addr.cpp`
- expected: gcc 16.2.0: error: taking address of an immediate function 'consteval int sq(int)' (cc=1); clang 23.1.7: error: cannot take address of consteval function 'sq' outside of an immediate invocation (cc=1)
- got: ftlc 0.5.5: cc=0, no diagnostic, binary runs rc=0
- standard: ISO C++20 [expr.prim.id]/3.4 (id-expression naming an immediate function allowed only as the postfix-expression of an immediate invocation) + [dcl.constexpr]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/immediate_function.html / consteval.html
- dedup: see `dedup-search.txt` / `issue-draft.md`
