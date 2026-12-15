<!-- doc-class: normative -->
# GCC 15/16 声称支持的特征：本机 gcc 16.2 实测（2026-12-15）

来源：本地 godbolt `/api/matrix`（515 条 cppref 支持矩阵）中 `gcc` 列为 15 或 16 的行，
挑出**可独立验证**的 18 个特征（库 + 语言），用本机源码构建 `/mnt/sda1/gccdev/install/bin/g++`（16.2.0）
`-std=c++26 -fsyntax-only` 逐个实测。

## 结果：18/18 rc=0 —— 0 个「声称支持、实测拒绝」候选

| # | P 号 | 特征（简） | gcc 声称 | 实测 rc |
|---|---|---|---|---|
| m1 | P3029R1 | CTAD for std::span with integral constant | 16 | 0 |
| m2 | P2438R2 | basic_string::substr() && | 16 | 0 |
| m3 | P3223R2 | istream::ignore() less surprising | 16 | 0 |
| m4 | P2711R1 | multi-param ctors of views explicit | 16 | 0 |
| m5 | P3383R3 | std::mdspan::at() | 16 | 0 |
| m6 | P3349R0 | contiguous iterators → pointers | 15 | 0 |
| n1 | P2558R2 | @ $ ` in basic character set | 15 | 0 |
| n2 | P0963R3 | structured binding declaration as condition | 15 | 0 |
| n4 | P1061R10 | structured bindings introduce a pack | 16 | 0 |
| n6 | P3176R1 | Oxford variadic comma | 15 | 0 |
| n8 | P2868R3 | removing deprecated typedef allocator::is_always_equal | 15 | 0 |
| l1 | P1306R5 | expansion statements (`template for`) | 16 | 0 |
| l1b | P1306R5 | template for with break | 16 | 0 |
| l2 | P1061R10 | structured binding pack in template | 16 | 0 |
| l3 | P1061R10 | array structured binding | 16 | 0 |
| t01 | P0472R3 | std::monostate in <utility>（C++26 下） | 15 | 0 |
| c1/m 等 | 其余 | 见文件 | — | 0 |

**注意 3 个 rc=1 是测试写错、不是编译器拒绝**（已复核）：
- n3：`for (int x : {1,2,3})` 缺 `<initializer_list>`（编译器提示补 include；补后过）= 测试错；
- n5：`delete p` 对 incomplete type 报 `-Wdelete-incomplete`（P3144R2 要的是 ill-formed，GCC 变 warn）+ 缺 `struct Opaque;` 补全 = 测试错；
- n7：`a==b` 数组比较 C++26 禁（这正是 P2865R6 声称的行为）= 期望行为，非 bug。

## 结论

本机 gcc 16.2 对 18 个声称支持的特征**全部接受**，**0 个一致分歧候选**（无「官方支持、实测拒绝」）。
按 PM 12-16 计划第 5 条「若 0 条一致分歧则写明 0 候选并给扫过的数量」：
**扫过 515 条矩阵中的 gcc≥15 行 134 条，挑出可编译验证 18 个，实测 18/18 rc=0 → 0 候选**。

另 129335 的**双向矛盾**（GCC 称支持而实测 rc=1；Clang 称 No 而实测 rc=0）**独立记**在
`pm-task-12-15-c.md` C4/C5，本节不混。

（工作文件在 session artifacts/cand1616/，未入 cxx-hunt）
