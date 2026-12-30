# 06-dynamic-cast-typeid-constexpr — DIFF

**Feature**: dynamic_cast and polymorphic typeid in constant expressions — P1327R1
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=32fa9d6624649387939bf57e6b2750f8
neg_typeid_constexpr.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=-6 same_out=NA out_md5=NA
probe_typeid.cpp: (see result.txt; gcc=clang reject, ftlc accept)
```

## Verdict: DIFF

正例 case.cpp（constexpr dynamic_cast + 运行时 typeid）三方 cc=0 同输出 md5 32fa9d6…；FTM 没有 __cpp 宏（P1327R1 无 FTM）。负例 neg_typeid_constexpr.cpp（typeid(*nullptr) 多态左值在常量表达式里）gcc/clang 拒 cc=1，**ftlc 收 cc=0 且运行 SIGABRT（-6）** → DIFF（min: diff/probe_typeid.cpp）。另 FTM 无。

### DIFF detail
- minimal repro: `probe_typeid.cpp`
- expected: gcc 16.2.0: error: 'constexpr int f()' called in a constant expression (cc=1); clang 23.1.7: error: constexpr function never produces a constant expression (cc=1)
- got: ftlc 0.5.5: cc=0, and the built binary aborts at run (rc=-6 SIGABRT) when evaluating the constexpr
- standard: ISO C++20 [expr.const]/5 (constant expression cannot evaluate typeid on a polymorphic glvalue whose value is null / [expr.const] "an lvalue-to-rvalue conversion ...", and typeid of a polymorphic type in a constant expression requires the class to be have a reachable definition and the expression must be a constant expression); cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constant_expression.html + typeid.html
- dedup: see `dedup-search.txt` / `issue-draft.md`
