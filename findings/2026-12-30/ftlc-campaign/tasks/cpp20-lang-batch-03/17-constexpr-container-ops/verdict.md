# 17-constexpr-container-ops — 支持

**Feature**: constexpr container operations (FTM)* — P0784R7
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=98921d78eb273d7be144dc117bca31a1
```

## Verdict: 支持

P0784R7 constexpr container operations：constexpr std::allocator/construct_at/destroy_at + constexpr new/delete 三方 cc=0 同输出 md5 98921d7…；注意 libstdc++ 11 + clang 23 的 std::vector 在 constexpr 函数内不能定义（clang 报非字面类型 before C++23，gcc/ftlc 都收 → gcc≠clang 非 DIFF），记录为 note 不判 DIFF。
