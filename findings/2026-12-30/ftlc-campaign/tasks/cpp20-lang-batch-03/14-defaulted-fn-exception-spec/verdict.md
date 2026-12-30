# 14-defaulted-fn-exception-spec — 支持

**Feature**: DR11: Explicitly defaulted functions with different exception specifications — P1286R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=411602d24c0051a0f1479383cb0f8d4d
neg_differs.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=d41d8cd98f00b204e9800998ecf8427e
neg_use_deleted.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
```

## Verdict: 支持

P1286R2 DR11：显式 defaulted 函数异常规格与隐式不同「定义为 deleted（非 ill-formed）」。case（同规格 defaulted dtor/copy-assign）三方 cc=0 同输出 md5 411602d…；负例 neg_use_deleted（基类虚析构 noexcept 覆写更松的 defaulted 析构）三方同拒 cc=1；另 14/neg_differs 三方同收。（用 std::is_constructible 探测 deleted 的 probe 三方都没按 DR11 判 deleted，gcc/clang/ftlc 一致，不算 DIFF，此处未计入交付。）
