# n4295-fold-expressions — 支持

**判定：支持**

- **规范**：N4295（Fold Expressions）；cppreference `language/fold.html`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/fold.html`）。
- **为什么引入**：C++11 参数包展开不能直接写二元/一元折叠，递归展开样板多；折叠表达式用一行表达 `(args + ...)`，并给出空包的单位元（`&&`→true、`||`→false、`,`→void()、其它为空包非法）。
- **用例**：`case.cpp` 覆盖一元右折叠 `(t+...)`、二元左折叠 `(0+...+t)`（空包=0）、右/左折叠减法差异（`sub_r=2` vs `sub_l=-6`）、`&&`/`||`（含空包值）、逗号折叠副作用打印、`sizeof` 求和。附加 `edge/e6_fold_ops.cpp` 覆盖 `*`、`<<`、`==`/`||` 混合包、空包二元、指针解引用 `(*t+...)` 三方输出 `6 4 1 0 3` 相同；非法反例 `edge/e10_fold_bad.cpp`（一元折叠包内含混合运算符 `(t && ... || t)`）与 `edge/e11_fold_empty.cpp`（空包一元 `+` 折叠）三方均 cc=1 拒绝。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 466b36041c8d892edf99071c3729cdcb，`sum_r=6 sum_b=9 empty_b=0 / sub_r=2 sub_l=-6 / all=1 all_empty=1 any=1 any_empty=0 / 1 2 3 / bytes=21`）。
- **FTM**：`__cpp_fold_expressions` ftlc=201603L 与 gcc/clang 相同。
- **判定：支持**。
