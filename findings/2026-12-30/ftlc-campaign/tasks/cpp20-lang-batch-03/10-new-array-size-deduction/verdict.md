# 10-new-array-size-deduction — 支持

**Feature**: DR11: Array size deduction in new-expressions — P1009R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=fe21b63879e80604474f812fdf14d6af
```

## Verdict: 支持

P1009R2 array size deduction in new-expressions：new int[]{…}、new char[]{"hi"}、嵌套聚合数组等三方 cc=0 同输出 md5 fe21b63…。
