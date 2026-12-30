# 02-constinit — 判定: 支持

**Feature 论文**: P1143R2

**引入动机与本地文档**: cppreference language/constinit.html（`__cpp_constinit` 201907L）+ compiler_support/20.html；ISO [dcl.constexpr]。引入动机：保证变量常量初始化，消除静态初始化顺序问题。

case.cpp：`constinit int a = f(21)`（constexpr 初始化）、零初始化、struct constexpr 构造、`extern constinit int ext`（声明+定义） —— 三方 cc=0、run_rc=0、stdout `ftm=201907 a=42 b=0 s=7 ext=9` md5 `9085bace71d0eba396821e663bf440dc`；`__cpp_constinit` 三方一致 201907L。
负例 neg_constinit_dynamic.cpp（`constinit int bad = counter;`，counter 为动态初始化全局变量）：三方 cc=1，gcc 报「'constinit' variable 'bad' does not have a constant initializer」，ftlc 同文本拒绝。

**判定：支持**（正例三方一致；非恒定初始化器三方一致拒绝；FTM 三方一致）。
