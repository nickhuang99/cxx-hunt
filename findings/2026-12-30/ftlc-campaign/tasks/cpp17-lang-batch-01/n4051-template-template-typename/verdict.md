# N4051 — typename in a template template parameter

## 判定
**支持**

## 为什么引入（[why]）
C++11 起 `typename` 已可用于普通模板类型参数，但模板模板参数仍只许 `class`；N4051 统一两者拼写，`template<template<typename> typename C>` 合法。
依据：cppreference language/template_parameters.html（"type-parameter-key - class or typename (since C++17)"）；草案 temp.arg.template.html / temp.param。

## 用例
- `case.cpp`：`template<template<typename> typename C>` 与 `template<template<typename> class C>` 互换、混合两个模板模板参数、实参为 class template；穿透验证值。
- `neg_non_template.cpp`：传非模板 `NotT` 必须被拒。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | neg_non_template.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `3 4 5 6` | cc=1 `type/value mismatch at argument 1 ...` |
| clang 23.1.7 | cc=0 run=0 `3 4 5 6` | cc=1 `template argument for template template parameter must be a class template or type alias template` |
| ftlc 0.5.5 | cc=0 run=0 `3 4 5 6` | cc=1 `expected a template name (template template argument)` |

输出 md5 三方一致：1b63484f1371。
