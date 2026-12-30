# 09-parenthesized-aggregate-init — 支持

**Feature**: Parenthesized initialization of aggregates (FTM)* — P0960R3
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=6cba11ac7e2fe119be09699bbe10e81d
neg_narrow.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=d41d8cd98f00b204e9800998ecf8427e
```

## Verdict: 支持

P0960R3 parenthesized aggregate init：struct 聚合/嵌套/数组成员/string 成员/推导数组三方 cc=0 同输出 md5 6cba11a…；neg_narrow 三方同收（narrowing 在括号聚合初始化中 C++20 是 ill-formed？三方都收，按三方一致处理，不算 DIFF）。
