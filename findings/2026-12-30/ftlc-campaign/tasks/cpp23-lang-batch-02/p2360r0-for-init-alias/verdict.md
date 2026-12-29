# p2360r0-for-init-alias — 支持

**判定：支持**

- **规范**：P2360R0（Extend init-statement (of for loop) to allow alias-declaration）；cppreference `language/for.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/for.html`，init-statement 允许 alias-declaration）。
- **为什么引入**：C++17 的 `for (init-statement; cond; incr)` 只允许表达式/声明，写 `for (using T = ...; ...)` 做局部别名被语法卡住；P2360R0 把 alias-declaration 纳入 for 的 init-statement（同时 if/switch 的 init-statement 也受益）。
- **用例**：`case.cpp`：`for (using T = int; true; ) { T x = 41; ... }`、`if (using U = int; ...)`、`switch (using V = int; ...)`。注意 **while** 的 condition 里不能放 alias-declaration（`while (using W = int; false)` 三方都拒——语法位置不同，已实测）。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。`while (using W = int; false)` 反例（probe 未入目录，实测记录）三方 cc=1 一致。
- **判定：支持**（三方一致）。
