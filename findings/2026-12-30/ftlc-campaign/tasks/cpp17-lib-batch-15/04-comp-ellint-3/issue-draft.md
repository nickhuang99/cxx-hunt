# [draft for HP review] C++17 special functions: the `comp_ellint_3(float...)` overload is missing — `std::comp_ellint_3(0.5f, 0.5f)` returns double

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Flags: `-std=c++17 -O0`

## Summary
C++17 [sf.cmath] declares for `std::comp_ellint_3` a `float` overload `float comp_ellint_3(float k, float nu)` (until C++23, when it became a
floating-point-type template). ftlc defines the `double`-parameter overload `std::comp_ellint_3(double...)` and the
separate-named `std::comp_ellint_3f(float...)`, but **not** the `float`-parameter overload named `comp_ellint_3`. So
`std::comp_ellint_3(0.5f, 0.5f)` silently promotes to double and has type `double`: gcc 16.2.0 and clang 23.1.7 both return `float`.

## Minimal repro (probe_float.cpp)
```cpp
#include <cmath>
#include <type_traits>
static_assert(std::is_same<decltype(std::comp_ellint_3(0.5f, 0.5f)), float>::value, "comp_ellint_3(float) must return float");
int main() {}
```

## Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | type of `std::comp_ellint_3(0.5f, 0.5f)` |
|---|---|---|
| gcc 16.2.0 | 0 | `float` |
| clang 23.1.7 | 0 | `float` |
| **ftlc 0.5.5** | **1** | `static assertion failed` (type is `double`) |

## Standard / docs
- C++17 [sf.cmath] / P0226R1: 每个特殊函数在 C++17 声明三个重载 `double f(double...)`, `float f(float...)`, `long double f(long double...)`（C++23 起改为浮点模板）。
- cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/comp_ellint_3.html`：
  `(1) float comp_ellint_3(...); double ...; long double ...; (since C++17) (until C++23)`。
- gcc 16.2.0 libstdc++ `bits/specfun.h` 给出显式 float 重载（如 `float beta(float,float)` 经 `__detail::__beta<float>`），clang 23.1.7 同头同结果。
- ftlc 0.5.5 源码 `src/rt/prelude/cmath.hpp:252 (double), 341 (float comp_ellint_3f)`：只有 `double` 形参的重载 + 另一个名字的 `comp_ellint_3f`（C 风格），**没有 `float` 形参的 `comp_ellint_3` 重载**；
  于是 `std::comp_ellint_3(0.5f, 0.5f)` 隐式提升到 `double`，返回 `double`。

## Impact
`auto r = std::comp_ellint_3(0.5f, 0.5f);` 在 ftlc 上类型是 `double`，在 gcc/clang 上是 `float`；`static_assert(is_same<...,float>)`、`std::is_same` 分发、
模板参数推导（如 `f(float)` 需隐式转回 float，丢精度语义 / -Wconversion 报警）都会分叉。

## 说明（root cause）
同一根因影响 13 个名字（见 batch-result.tsv 的 DIFF 行）：beta, comp_ellint_1/2/3, ellint_1/2/3, expint, hermite, legendre,
laguerre, riemann_zeta, sph_legendre。bessel/neumann/sph_bessel/sph_neumann 4 个名字通过 `__FTL_BS2/__FTL_BSN` 宏有 `float f(float,float)`
重载，返回 float，三方一致（不是本缺陷的一部分）。

## Dedup
见 `dedup-search.txt`：0 命中同缺陷（只有 #701 / #1374 / #1536 相关但不同）。New candidate.
