# 05-constexpr-trivial-default-init — 判定: 支持

**Feature 论文**: P1331R2

**引入动机与本地文档**: cppreference language/constexpr.html（`__cpp_constexpr` 201907L「Trivial default initialization and asm-declaration in constexpr functions」）；ISO [dcl.constexpr] / P1331R2。引入动机：constexpr 函数里允许未初始化的平凡类型局部变量（只要读之前已赋值）。

case.cpp：`constexpr int f(){ int a; a = 5; return a*2; }` with `static_assert(f()==10)` —— 三方 cc=0、run_rc=0、stdout `10` md5 `31d30eea8d0968d6458e0ad0027c9f80`。
负例 neg_constexpr_uninit.cpp（`constexpr int g(){ int a; return a; } constexpr int v = g();` 读未初始化值）：三方 cc=1（gcc「the value of 'a' is not usable in a constant expression」，ftlc 同类报错）。

**判定：支持**（正例三方一致；读未初始化值的负例三方一致拒绝）。
