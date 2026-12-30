# [draft for HP review] C++17 special functions: the `sph_legendre(float...)` overload is missing — `std::sph_legendre(3, 0, 1.0f)` returns double

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Flags: `-std=c++17 -O0`

## Summary
C++17 [sf.cmath] declares for `std::sph_legendre` a `float` overload `float sph_legendre(unsigned l, unsigned m, float theta)` (until C++23, when it became a
floating-point-type template). ftlc defines the `double`-parameter overload `std::sph_legendre(double...)` and the
separate-named `std::sph_legendref(float...)`, but **not** the `float`-parameter overload named `sph_legendre`. So
`std::sph_legendre(3, 0, 1.0f)` silently promotes to double and has type `double`: gcc 16.2.0 and clang 23.1.7 both return `float`.

## Minimal repro (probe_float.cpp)
```cpp
#include <cmath>
#include <type_traits>
static_assert(std::is_same<decltype(std::sph_legendre(3, 0, 1.0f)), float>::value, "sph_legendre(float) must return float");
int main() {}
```

## Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | type of `std::sph_legendre(3, 0, 1.0f)` |
|---|---|---|
| gcc 16.2.0 | 0 | `float` |
| clang 23.1.7 | 0 | `float` |
| **ftlc 0.5.5** | **1** | `static assertion failed` (type is `double`) |

## Standard / docs
- C++17 [sf.cmath] / P0226R1: 每个特殊函数在 C++17 声明三个重载 `double f(double...)`, `float f(float...)`, `long double f(long double...)`（C++23 起改为浮点模板）。
- cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/sph_legendre.html`：
  `(1) float sph_legendre(...); double ...; long double ...; (since C++17) (until C++23)`。
- gcc 16.2.0 libstdc++ `bits/specfun.h` 给出显式 float 重载（如 `float beta(float,float)` 经 `__detail::__beta<float>`），clang 23.1.7 同头同结果。
- ftlc 0.5.5 源码 `src/rt/prelude/cmath.hpp:180 (double), 337 (float sph_legendref)`：只有 `double` 形参的重载 + 另一个名字的 `sph_legendref`（C 风格），**没有 `float` 形参的 `sph_legendre` 重载**；
  于是 `std::sph_legendre(3, 0, 1.0f)` 隐式提升到 `double`，返回 `double`。

## Impact
`auto r = std::sph_legendre(3, 0, 1.0f);` 在 ftlc 上类型是 `double`，在 gcc/clang 上是 `float`；`static_assert(is_same<...,float>)`、`std::is_same` 分发、
模板参数推导（如 `f(float)` 需隐式转回 float，丢精度语义 / -Wconversion 报警）都会分叉。

## 说明（root cause）
同一根因影响 13 个名字（见 batch-result.tsv 的 DIFF 行）：beta, comp_ellint_1/2/3, ellint_1/2/3, expint, hermite, legendre,
laguerre, riemann_zeta, sph_legendre。bessel/neumann/sph_bessel/sph_neumann 4 个名字通过 `__FTL_BS2/__FTL_BSN` 宏有 `float f(float,float)`
重载，返回 float，三方一致（不是本缺陷的一部分）。

## Dedup
见 `dedup-search.txt`：0 命中同缺陷（只有 #701 / #1374 / #1536 相关但不同）。New candidate.
