# 03-nested-inline-namespaces — 支持

**Feature**: Nested inline namespaces — P1094R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=4d5029229708f2a3183da4c6f18d47b4
neg_mixed.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=d41d8cd98f00b204e9800998ecf8427e
```

## Verdict: 支持

P1094R2 nested namespace definition `namespace A::B::C {}` + `namespace A::inline D {}`；正例/neg_mixed 三方 cc=0 同输出 md5 4d50292…。
