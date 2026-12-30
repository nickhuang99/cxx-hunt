# 15-nttp-class-types — 判定: 支持

**Feature 论文**: P1907R1

**引入动机与本地文档**: cppreference template_parameters.html「Constant template parameter」+ compiler_support/20.html（P1907R1，gcc 10 partial / clang 11 partial）；ISO [temp.param]/6。引入动机：允许字面量结构化类类型（所有成员 public+结构可比较）作为非类型模板参数。

case.cpp：`struct FixedString`（数组成员 + 默认 `operator==`）作 NTTP，`AutoTag<42>`；探针 n15a（`struct A{int x;}` 作 NTTP）、n15b（auto NTTP `T<5>`、`T<2.5>`）—— 三方 cc=0、run_rc=0、stdout `a 42` md5 `cbf0d75b7674d040a7ca0c28e19c1f39`（n15a/n15b 也三方一致）。
负例 neg_nttp_nonstructural.cpp（有 private 成员的非结构化类型作 NTTP）：三方 cc=1，ftlc 报「'P' cannot be a template argument: it is not a structural type」。
FTM `__cpp_nontype_template_args`：ftlc 201911 = gcc 201911，clang 23.1.7 报 201411（clang 自身滞后，非 ftlc 问题）。

**判定：支持**（结构化类类型 NTTP 正/负例三方一致）。
