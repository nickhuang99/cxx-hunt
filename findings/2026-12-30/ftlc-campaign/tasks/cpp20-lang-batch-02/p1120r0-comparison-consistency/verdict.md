# p1120r0-comparison-consistency — 判定: 支持

**feature**: Consistency improvements for comparisons
**paper**: P1120R0

**特性**：P1120R0「Consistency improvements for comparisons」（C++20；gcc 10 / clang 8 partial）。**为什么引入**：弃用枚举与浮点的两向比较、弃用数组两向比较，并允许非作用域枚举与整数做 `<=>`（WG21 P1120R0 原文；cppreference `language/operator_comparison.html`）。

**case.cpp**：`x < 3.7`（弃用但合法）、`arr1 == arr2`（弃用但合法）、`e0 < e1` — 三方 cc=0 run=0，输出 `1 0 1`（md5 cf18b4c34de244b4ef5db80b5e81b974）一致（gcc/clang 有弃用告警）。

**probe_enum_spaceship.cpp**（`x <=> 1` 非作用域枚举 vs 整数）：gcc cc=0 / ftlc cc=0 输出 1；clang 23.1.7 cc=1（`argument to 'operator<=>' cannot be narrowed`）—— clang 对 P1120R0 标注 partial（cppreference compiler_support/20.html：clang 8 (partial)），**非 ftlc 缺陷**。

**判定：支持**（正例三方一致；clang 本身 P1120R0 partial 拒绝的探针不计 ftlc DIFF）。
