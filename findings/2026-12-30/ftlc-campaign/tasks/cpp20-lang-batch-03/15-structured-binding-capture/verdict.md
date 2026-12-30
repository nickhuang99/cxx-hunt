# 15-structured-binding-capture — 支持

**Feature**: Lambda capture and storage class specifiers of structured bindings — P1091R3P1381R1
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=175001ca94054f50a1a51cdcf9ee6e16
neg_storage_class.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=3 clang_run=3 ftlc_run=3 same_out=true out_md5=d41d8cd98f00b204e9800998ecf8427e
```

## Verdict: 支持

P1091R3/P1381R1 structured bindings 的 lambda 捕获 + storage-class：正例三方 cc=0 同输出 md5 175001c…；neg_storage_class（static auto [s1,s2] 在 block scope）三方同 cc=0 run=3。
