# 07-union-active-member-constexpr — DIFF

**Feature**: Changing the active member of a union inside constexpr (FTM)* — P1330R0
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=7efd8e828c42580d6b3a36336533b453
neg_read_inactive.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=65 same_out=NA out_md5=NA
min_union_inactive_constexpr.cpp: (see result.txt; gcc=clang reject, ftlc accept)
```

## Verdict: DIFF

P1330R0 正例（constexpr union 内切换 active member：trivial 赋值）三方 cc=0 同输出 md5 7efd8e8…；负例 neg_read_inactive.cpp（在常量表达式里读 inactive member u.i while active=u.c）gcc/clang 拒 cc=1，**ftlc 收 cc=0（运行 rc=65）** → DIFF（min: diff/min_union_inactive_constexpr.cpp）。

### DIFF detail
- minimal repro: `min_union_inactive_constexpr.cpp`
- expected: gcc 16.2.0: error: accessing 'U::i' member instead of active 'U::c' member in constant expression (cc=1); clang 23.1.7: error: constexpr variable 'x' must be initialized by a constant expression (cc=1)
- got: ftlc 0.5.5: cc=0, binary runs and returns 65 (the stale int value read)
- standard: ISO C++20 [expr.const]/5.8 (lvalue-to-rvalue conversion applied to a glvalue that refers to an object outside its lifetime / a non-active union member) + [class.union] note; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constant_expression.html (constant expression rules) + union.html
- dedup: see `dedup-search.txt` / `issue-draft.md`
