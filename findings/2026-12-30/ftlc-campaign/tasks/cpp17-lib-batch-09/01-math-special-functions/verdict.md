# 01-math-special-functions — 支持

## 判定
**支持**（主用例 case.cpp 三方一致；long double 重载缺失单列记录 → 见 19/20 目录的 DIFF，本目录不重复计）

## feature / 为什么引入（why）
- feature: Mathematical special functions（`std::cyl_bessel_j` / `std::beta` / `std::riemann_zeta` /
  `std::comp_ellint_1,2,3` / `std::sph_bessel` / `std::sph_neumann` / `std::legendre` / `std::hermite` / …）
- paper: P0226R1（tr.c.math 并入 C++17 `<cmath>`），ISO [sf.cmath]
- why: C++17 把 TR 29124 的特殊函数（Bessel、beta、Riemann zeta、椭圆积分、Laguerre/Legendre/Hermite 多项式）
  纳入 `<cmath>`，科学计算不再依赖 TR1/Boost 扩展。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions.html`；
  ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[sf.cmath]）。

## 用例（case.cpp）
double 形态：cyl_bessel_j / cyl_neumann / cyl_bessel_i、beta / riemann_zeta / expint、
comp_ellint_1 / comp_ellint_2、sph_bessel / sph_neumann、legendre / hermite；
边界：riemann_zeta(1.0) 极性 NaN 判定（`isnan`）；
类型：`static_assert(is_same<decltype(cyl_bessel_j(0.0,1.0)), double>)` 与 float 重载返回 float。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a7cd26c9dbeb |
| clang 23.1.7 | 0 | 0 | a7cd26c9dbeb |
| ftlc 0.5.5 | 0 | 0 | a7cd26c9dbeb |

输出（md5 a7cd26c9dbeb）：`0.765198 0.234786 0.565159 / 0.083333 1.644934 1.895118 / 1.685750 1.467462 / 0.062035 -3.605018 / -0.125000 -1.000000 / nan=0`。

## FTM
`__cpp_lib_math_special_functions`：gcc=clang=201603L，**ftlc 未定义** → 属 known **#701** 族
（ftlc docs/differences.md 明说 C 的 Bessel 不提供且该宏不定义；功能本身已实现，主用例三方一致）。

## 结论
支持。long double 重载（`assoc_laguerrel` 等 15 个）缺失是单独缺陷，记录在 19-assoc-laguerre / 20-assoc-legendre。
