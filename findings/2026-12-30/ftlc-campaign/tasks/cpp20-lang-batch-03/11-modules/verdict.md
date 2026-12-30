# 11-modules — ftlc-unsupported

**Feature**: Modules (FTM)* — P1103R3
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
```

## Verdict: ftlc-unsupported

P1103R3 modules：gcc -std=c++20 拒（提示 -fmodules）cc=1、clang 因无 main 链接错 cc=1；ftlc 报 `error: FTLC does not support C++ modules other than \`import std;\`` cc=1。按四态判 ftlc-unsupported。
