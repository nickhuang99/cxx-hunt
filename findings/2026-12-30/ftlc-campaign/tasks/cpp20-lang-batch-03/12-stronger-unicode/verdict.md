# 12-stronger-unicode — 支持

**Feature**: Stronger Unicode requirements — P1041R4P1139R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=72962d24747890d243c2e2548c7b22e0
neg_combining.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
neg_ucn_bad.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
```

## Verdict: 支持

P1041R4/P1139R2 stronger Unicode：UCN 标识符（é/Cyrillic）三方 cc=0 同输出 md5 72962d2…；neg_combining（U+0301 起头）、neg_ucn_bad（U+00A0）三方同拒 cc=1。
