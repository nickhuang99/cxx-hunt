# 16-utility-feature-test - library feature-test macros in <version> (__cpp_lib_concepts / __cpp_lib_ranges / __cpp_lib_integer_comparison_functions)

**判定：DIFF**

- **feature**：library feature-test macros in <version> (__cpp_lib_concepts / __cpp_lib_ranges / __cpp_lib_integer_comparison_functions)（N/A）
- **page**：cppreference `en/cpp/utility/feature_test.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/feature_test.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 5f37d21076c8 | `concepts=202207\nranges=202302\nintcmp=202002\nconstexpr_tt=missing\n` |
| clang | 0 | 0 | 5f37d21076c8 | `concepts=202207\nranges=202302\nintcmp=202002\nconstexpr_tt=missing\n` |
| ftlc | 0 | 0 | 8410e904f976 | `concepts=202002\nranges=201911\nintcmp=202002\nconstexpr_tt=missing\n` |
- **三方同输出**：false
- **备注**：KNOWN #701 (no new issue): __cpp_lib_concepts 202002 (gcc/clang 202207), __cpp_lib_ranges 201911 (gcc/clang 202302); __cpp_lib_integer_comparison_functions 202002 identical 3-way; dedup-search.txt
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
