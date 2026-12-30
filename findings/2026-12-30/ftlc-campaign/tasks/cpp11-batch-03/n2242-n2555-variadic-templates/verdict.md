# n2242-n2555-variadic-templates — 支持

**Feature**: Variadic templates — N2242 + N2555 — ISO C++11 [temp.variadic]
**Why introduced**: 任意数量类型/值参数包与递归展开，`std::tuple`、`forward` 等库设施的语言基础。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/parameter_pack.html`；cxx-2026-12-02 [temp.variadic]。

## 用例（穿透）
- `case.cpp`：`sizeof...(Ts)`（含空包）、包展开求和 `{0, (t += args, 0)...}`、递归 `maxof`、偏特化递归 Tuple、模板模板参数 `template<template<class...> class C, class... Ts>` + `cnt((Tuple<int,int,char>*)0)`、递归 `print` 展开。三方 cc=0 run=0，stdout 逐字节相同 md5 `0687cfc844b92487e6a63429c5bb83f2`（`count=0 3 / sum=10 / max=9 / tuple=5 x / cnt=3 / 7 8 9 / empty=1`）。
- `e_var_array.cpp`（`int a[] = { sizeof(t)... }` 值包展开）：三方 md5 `aa6ed9e0f26a6eba784aae8267df1951`（`13`）。
- `neg_pack_mismatch.cpp`（`f(1,2,3)` 转发给 `g(int,int)`）：三方 cc=1 一致拒绝。
- `var_trailing_nonpack.cpp`（`template<class... Ts, class U> int f(U)`）：三方 cc=0 一致接受（C++11 允许包后还有可推导参数）。
- FTM：`__cpp_variadic_templates` ftlc=gcc=clang=200704L。

## 判定：支持
