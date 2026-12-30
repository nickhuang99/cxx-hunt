# 16-array-unknown-bound-conv — 支持

**Feature**: Permit conversions to arrays of unknown bound — P0388R4
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=2362abe4a63fc4ce042fc825079eedce
```

## Verdict: 支持

P0388R4 conversions to arrays of unknown bound：int (&u)[] = arr; int (*p)[] = &arr; 函数参数 int(&)[] 三方 cc=0 同输出 md5 2362abe…。
