# 01-volatile-deprecations — 判定: 支持

**Feature 论文**: P1152R4

**引入动机与本地文档**: cppreference language/volatile.html + compiler_support/20.html（P1152R4）；ISO [dcl.type.cv]。引入动机：对 volatile 的复合赋值/自增/volatile 限定的形参/返回/结构化绑定是误用，标记 deprecated（C++20 仍合法，C++26 移除）。

case.cpp：`v += 1; v++; v--;`、`void f(volatile int)`、`volatile int g()`、结构化绑定中 volatile 隐藏变量 —— 三方 cc=0、run_rc=0、stdout `1 1 7 7` md5 `82d81c7c92871f42b02dc4ef155ce1a6`。
诊断侧：gcc 16.2.0 与 clang 23.1.7 对 `volatile` 限定形参、复合赋值、++ 发出 `-Wvolatile` 弃用警告；ftlc 0.5.5 不报弃用警告（cc 仍为 0）。属警告差异，非语义/编译差异（标准为「deprecated」而不是 ill-formed）。

**判定：支持**（三方编译/运行一致、输出逐字节相同；ftlc 不发射 volatile 弃用警告，仅诊断差异）。
