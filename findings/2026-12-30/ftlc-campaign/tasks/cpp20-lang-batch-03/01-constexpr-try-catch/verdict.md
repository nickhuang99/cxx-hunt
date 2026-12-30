# 01-constexpr-try-catch — 支持

**Feature**: constexpr try-catch blocks — P1002R1
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=0f410b22696ff10feb3b60cc4b2e0e83
neg_throw.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
neg_uncaught.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
```

## Verdict: 支持

P1002R1: constexpr try/catch 在 cppreference/ISO 上「try-catch block 可用于 constexpr 函数，但 throw 路径在常量求值时非法」；正例 case.cpp（非抛路径 static_assert + 运行时抛出/捕获）三方 rc=0 同输出；neg_throw (constexpr 求值中抛出被捕获) / neg_uncaught (未捕获) 三方同拒 cc=1。
