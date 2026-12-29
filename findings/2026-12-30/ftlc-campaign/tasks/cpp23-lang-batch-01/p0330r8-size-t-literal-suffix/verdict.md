# p0330r8-size-t-literal-suffix — 支持

**判定：支持**

- **规范**：P0330R8（Literal suffix for (signed) size_t）；cppreference `language/integer_literal.html` / `feature_test.html`（`__cpp_size_t_suffix`）。
- **为什么引入**：C++23 之前无法直接写 `std::size_t` 类型字面量，只能靠 `static_cast`/`size_t` 常量；`uz`/`zu` 后缀直接给出 `size_t` 字面量，避免窄化、符号比较、变参传递时的类型错。
- **用例**：`case.cpp` 覆盖 `42uz`/`42zu` 类型 static_assert（`size_t`）、十六/八/二进制/分隔符、64 位最大值 `0xFFFFFFFFFFFFFFFFuz`、`1uz+1` 的 usual arithmetic conversions、`sizeof` 类型。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，输出逐字节相同（md5 29af0f1a1c681e3f6c941677110f8d6e，`a=42 b=42 c=42 h=255 o=63 bn=10 sep=1000000 big=18446744073709551615` / `sz=8`）。
- **反例**：`ext_bad_suffix.cpp`（`1.0uz`、`1luz`）三方均拒（gcc_cc=1 clang_cc=1 ftlc_cc=1）。
- **FTM**：`__cpp_size_t_suffix=202011L`，ftlc=gcc=clang。
- **判定：支持**。
