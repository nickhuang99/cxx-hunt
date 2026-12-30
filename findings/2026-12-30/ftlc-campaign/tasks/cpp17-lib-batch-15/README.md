# cpp17-lib-batch-15 — C++17 numeric special functions 三方实测（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）

- 口径：`-std=c++17 -O0`，ftlc `FTLC_NOCACHE=1`；沙盒 /tmp。
- 20 个 slug 目录，每个含 `case.cpp` / `cmd.txt` / `result.txt` / `verdict.md`；DIFF 者另有
  `probe_float.cpp`（最小复现）、`probe_long_double.cpp`（记录已知 #1374）、`issue-draft.md`、`dedup-search.txt`。
- 复跑：`python3 run_batch.py [slug...]`（生成 result.txt/cmd.txt）。

## 结论分布
- **7 支持**：05-cyl-bessel-i, 06-cyl-bessel-j, 07-cyl-bessel-k, 08-cyl-neumann, 17-sph-bessel, 19-sph-neumann, 20-common-math-functions
- **13 DIFF**：01-beta, 02-comp-ellint-1, 03-comp-ellint-2, 04-comp-ellint-3, 09-ellint-1, 10-ellint-2, 11-ellint-3,
  12-expint, 13-hermite, 14-legendre, 15-laguerre, 16-riemann-zeta, 18-sph-legendre

## DIFF 根因（新候选，13 个名字同根因）
C++17 [sf.cmath]（P0226R1）对每个特殊函数声明三个重载：`double f(double..)`, `float f(float..)`, `long double f(long double..)`
（cppreference `(1) float beta(float,float); ... (since C++17) (until C++23)`）。ftlc 只有 `double` 形参重载 + 另一个名字的
`f`f(float..)`（C 风格名），**没有 float 形参的同名重载**；因此 `std::beta(2.0f,3.0f)`、`std::hermite(3,0.5f)` 等 13 个调用
隐式提升到 double，返回类型是 `double` 而非 `float`（gcc 16.2.0 / clang 23.1.7 都返回 float，`static_assert(is_same<...,float>)` 通过）。
源码：`src/rt/prelude/cmath.hpp:143,161,179,193,242,246,252,295,311`（double 重载）与 `:332-346`（`*f` 名字形式）。
bessel/neumann/sph_* 4 个名字通过 `__FTL_BS2/__FTL_BSN`（cmath.hpp:762-779）提供 `float N(float,float)`，三方一致，故为「支持」。

## 非本批 DIFF / 不重报
- long double `*l` 15 个重载缺失：已知 **#1374**（open）→ 各 DIFF 目录 `probe_long_double.cpp` 仅作记录。
- `__cpp_lib_math_special_functions` ftlc 未定义：known **#701**（按约束不重报）。
- 13 个 DIFF 共用一份 issue-draft 口径（每个目录各一份），查重 0 命中同缺陷 → 新候选。

## 备注（方法）
- case.cpp 里用 `static_assert(is_same<decltype(f(...f)), float>)` 而不是只看数值，才能抓到返回类型分叉。
- 20-common-math-functions 里 `std::remquo` 的实参求值顺序未指定（gcc 先调后取 q → 0，clang 取 q 后调 → 3），改为先调后打印后三方一致。
- 三参数 `std::hypot`：`hypotf` 是 C 的两参函数，必须用 `std::hypot(3.0f,4.0f,12.0f)`。
