# 01-library-feature-test-macros — Library feature-test macros (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：Library feature-test macros · **paper**：P0941R2 (SD-6 / [version.syn]) · **cxx std**：C++20 · **page**：cppreference `cpp/utility/feature_test`
- **为什么引入**：令库特性可用 __cpp_lib_* 宏在预处理期探测（<version> 中集中定义），使同一个程序能按标准库实际能力分支。
- **用例** (`case.cpp`)：<version> + <compare>/<source_location>/<bit>/<utility> 下打印 5 个宏（__cpp_lib_three_way_comparison / source_location / bitops / integer_comparison_functions / is_constant_evaluated），并用 `#if defined(...) && __cpp_lib_three_way_comparison >= 201907L` 做预处理期门控；neg_macro_missing.cpp 对所有已定义宏写 `#error`，验证其存在（三面 cc=1 预期）。
- **实测**：三方 cc=0，run_rc=0，md5 c4d89c5007489d91a102d5115bc00fb2 一致：`three_way=201907|srcloc=201907|bitops=201907|intcmp=202002|is_const_eval=201811|gate=1`。ftlc `-dM -E` 与 gcc/clang 的这 5 个宏值完全一致（非 #701 差异）。
- **注**：neg_macro_missing 三方 cc=1（预期，因为宏确实已定义）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
