# 19-assoc-laguerre — DIFF（double/float 支持；long double 重载缺失）

## 判定
**DIFF**（case.cpp 三方一致；probe_long_double.cpp：gcc=clang 接受而 ftlc 拒绝合法 C++17 → rejects-valid，查重 0 命中）

## feature / 为什么引入（why）
- feature: `std::assoc_laguerre` / `std::assoc_laguerref` / `std::assoc_laguerrel`（`<cmath>`）
- paper: P0226R1（tr.c.math），ISO [sf.cmath]
- why: 关联 Laguerre 多项式 L_n^m(x) 从 TR 29124 纳入 C++17 `<cmath>`，提供 double / float / long double 三种重载。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/assoc_laguerre.html`（pages 标题即
  "std::assoc_laguerre, std::assoc_laguerref, std::assoc_laguerrel"）

## 用例
- case.cpp（正例）：`assoc_laguerre(2,1,0.5)=1.625`、`(0,0,0.5)=1`、`(1,1,0.5)=1.5`；
  `assoc_laguerref(1,1,0.5f)`；`static_assert` 返回 double / float。
- probe_long_double.cpp（最小复现，DIFF）：`std::assoc_laguerrel(1, 1, 0.5L)`。

## 三方结果（-std=c++17 -O0，见 result.txt / cmd.txt）
case.cpp：gcc cc=0 run=0 md5 b470c40f1c3c；clang 同；ftlc 同。
probe_long_double.cpp：
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 0 | run=0，输出 `1.5000` (md5 1eb701197d68) |
| clang 23.1.7 | 0 | run=0，同一输出 |
| ftlc 0.5.5 | **1** | `error: use of undeclared identifier 'assoc_laguerrel'` |

## 判定依据
- 标准：C++17 `<cmath>` synopsis（[sf.cmath]）为每个特殊函数提供 3 个重载：double `assoc_laguerre`,
  float `assoc_laguerref`, long double `assoc_laguerrel`。
- ftlc 只实现前两个（`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/cmath.hpp:152,335`：
  `assoc_laguerre(unsigned,unsigned,double)` 与 `assoc_laguerref`），**没有 `assoc_laguerrel` 及任何 long double
  形态**；→ 拒绝合法 C++17 程序（rejects-valid）。
- 扫描 69 个特殊函数名 × 三形态：ftlc 缺 15 个 `...l` 重载（assoc_laguerrel, assoc_legendrel, betal,
  comp_ellint_1l/2l/3l, ellint_1l/2l/3l, expintl, hermitel, legendrel, laguerrel, riemann_zetal, sph_legendrel），
  gcc=clang 全部接受。
- 查重（dedup-search.txt）：`assoc_laguerrel` 0、`assoc_laguerre` 仅 #701(FTM)、`assoc_laguerrel OR assoc_legendrel` 0、
  `"long double" "special functions"` 0、`math_special_functions long double` 0 → **0 命中，新候选**（issue-draft.md）。
- 注：ftlc docs/differences.md 的 long double 差异段只谈精度/errno/复数，**未声明缺这些重载**。
