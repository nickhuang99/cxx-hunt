# 06-constexpr-unevaluated-asm — 判定: 支持

**Feature 论文**: P1668R1

**引入动机与本地文档**: cppreference language/constexpr.html（`__cpp_constexpr` 201907L「Trivial default initialization and asm-declaration in constexpr functions」）+ compiler_support/20.html；ISO [dcl.asm] / [expr.const]。引入动机：允许 constexpr 函数体内出现不被求值的 asm 声明（例如 `if (x<0) asm("nop")` 这种常量求值路径不经过的写法）。

case.cpp：`constexpr int f(int x){ if (x<0) { asm("nop"); return 0; } return x+1; }` + `static_assert(f(1)==2)` —— 三方 cc=0、run_rc=0、stdout `0` md5 `897316929176464ebc9ad085f31e7284`。
边界（探针，非本 case）：无条件 `asm("nop");` 写在 constexpr 函数体内、仅运行时调用——gcc 16 只发 `warning: inline assembly is not a constant expression [-Winvalid-constexpr]`（cc=0），clang 23 直接 error `constexpr function never produces a constant expression`（cc=1），ftlc 0.5.5 cc=0。gcc 与 clang 相互分歧，不计 ftlc DIFF；对「常量求值路径确实走到 asm」的负例（static_assert 调用）三方均 cc=1 拒绝。

**判定：支持**（三方一致；gcc/clang 对体内未求值 asm 的诊断口径不同，已在探针记录）。
