# HP 验收 · cpp17-lib-batch-15（task 01a2c666-5afb-732d-9042-c5a9339281b5，C++17 numeric+types 20 成员）

- 20 成员：6 支持 + 14 DIFF（2 根因：float-parameter 重载缺失 13 名 + long double #1374 既有）→ **1 条新 issue #1578**
- HP 亲测（-std=c++17 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：`static_assert(is_same<decltype(std::beta(2.0f,3.0f)),float>)` ftlc 0.5.5=1、0.5.6=1（static assertion failed）、gcc=0、clang=0 → 13 个特殊函数（beta, comp_ellint_1/2/3, ellint_1/2/3, expint, hermite, legendre, laguerre, riemann_zeta, sph_legendre）的 float 形参同名重载缺失，统一并到 **#1578**（godbolt hdvhMdavY）
- `*l` long double 15 名缺失 → **known #1374**（open，我们今日提），不重提
- 查重：beta float overload→0、special functions float→2(#1374 不同、#701)、beta(float)→1(#701)、special math float overload→0
- 结论：worker 交付真实；1 条新 issue #1578 正文含 godbolt 短链 + Dedup。
