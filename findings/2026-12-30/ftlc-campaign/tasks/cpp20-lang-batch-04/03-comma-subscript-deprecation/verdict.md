# 03-comma-subscript-deprecation — 判定: 支持

**Feature 论文**: P1161R3

**引入动机与本地文档**: cppreference language/operator_member_access.html / compiler_support/20.html；ISO [expr.sub]。引入动机：`a[b, c]` 里的逗号是典型笔误（应为 `a[b][c]`），C++20 弃用（C++23 移除）。

case.cpp：`arr[(i, j)]` 弃用写法 + `m[i][j]` 链式下标 + `arr[i]` —— 三方 cc=0、run_rc=0、stdout `2 6 1` md5 `5e4d9ecf43c4f08aa868c65832b1ede9`。
诊断：clang 23 发 `warning: left operand of comma operator has no effect`；gcc 16 与 ftlc 0.5.5 无警告（仅诊断差异，C++20 阶段仍合法）。

**判定：支持**（三方编译/运行/输出一致；弃用诊断 gcc/ftlc 未发，非语义差异）。
