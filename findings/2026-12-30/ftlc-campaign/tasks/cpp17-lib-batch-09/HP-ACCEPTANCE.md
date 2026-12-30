# HP 验收 · cpp17-lib-batch-09（task 01a2c5a4-bb85-7953-b87e-85f1d2c575bb，C++17 algorithm/numeric 20 成员）

- 20 成员：15 支持 + 5 DIFF（其中 2 条 known 不重提，3 条真新）
- HP 亲测（-std=c++17 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 02-gcd probe_bool.cpp：ftlc=0 gcc=1 clang=1 → known #1046（open），不重提
  - 03-lcm 同 gcd 类 → known #1046
  - 10-ranges-sort/case.cpp：ftlc=0 gcc=1 clang=1 → 新 issue **#1373**（C++20 std::ranges 泄漏进 C++17，godbolt KrYMYsY6a）
  - 19-assoc-laguerre/probe_long_double.cpp：ftlc=1 gcc=0（clang 链接缺 libstdc++ 动态库非编译差）→ 新 issue **#1374**（cmath 15 个 long double *l 重载全缺；正文 15 名单已按 draft 更正为 riemann_zetal/sph_legendrel），godbolt j1To77h5M
  - 20-assoc-legendre 同 19 根因 → 合并进 #1374（一条 issue 覆盖 15 名）
  - 正对照 01-math-special-functions/case.cpp、04-reduce/case.cpp 三方一致
- 查重（API 现查）：gcd→#1046；"std::ranges" C++17→2 条已关闭无关；assoc_laguerre→仅 #701；"long double" special functions→0
- 结论：worker 交付真实；2 条新 issue（#1373/#1374），#1046 不重提。
- 注：worker 的 19/20 probe 里 clang 报 rc=1 是链接期缺 -lstdc++（HP 复测补 -L/-lstdc++ 后 clang 编译通过），不影响 DIFF 判定（ftlc 是编译期 undeclared identifier）。

- 今日累计口径（2026-12-30 15:2x API 现查）：今日新建 issue 总数 = **133 条**（author=nickhuang99, created:2026-12-30）；取数与分解见 ../../NUMBERING.md。
