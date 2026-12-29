# p2493r0-cpp-concepts-ftm — 判定: DIFF

**特性**：P2493R0「Adjusting the value of feature-test macro __cpp_concepts」（DR20，C++23）。**为什么引入**：C++20 的 conditional trivial special member functions（P0848R3）定完后 `__cpp_concepts` 的值应从 201907L 更新为 **202002L**（cppreference `feature_test.html` `__cpp_concepts 201907L (C++20) P0734R0 P1084R2 P1452R2 · 202002L P0848R3 P2493R0`）；此 DR 就是修改宏值。
**正例 case.cpp**（概念定义/requires/重载 + 打印 `__cpp_concepts`）：三方 cc=0，gcc 与 clang 输出 `__cpp_concepts=202002 ...`（md5 bc4b38ee1cca7f6425050d2d9d33b4ed），**ftlc 输出 `__cpp_concepts=201907 ...`**（md5 294e2c1175972f012c052bd6c0b4be76）→ 运行输出不同。
**反例 neg_ftm_value.cpp**（`#if __cpp_concepts < 202002L #error #endif`）：gcc=0 clang=0（输出 `cpp_concepts=202002`），ftlc cc=1：`#error "__cpp_concepts is below the P2493R0 value 202002L"`。FTM 探针：ftlc `-dM` → `__cpp_concepts 201907L`；gcc 16.2.0 → `202002L`；clang 23.1.7 → `202002`。
**查重**：GitHub search `repo:rysana-os/ftlc __cpp_concepts` 命中 **#701 (open)**：`<version>: 43 feature-test macros are not defined and 15 have an older value`，正文表列 `| __cpp_concepts | 201907 | 202002 | conditionally trivial special member functions |` → **已知 issue**，无需新开。
**判定：DIFF**（gcc=clang=202002，ftlc=201907；已由 #701 跟踪）。
