# p0849r8-auto-cast — 支持

**判定：支持**

- **规范**：P0849R8（auto(x) and auto{x}）；cppreference `language/auto.html`（auto(x) 衰减拷贝）+ `feature_test.html`（`__cpp_auto_cast`）。
- **为什么引入**：语言里无法直接取得表达式的 decay 后 prvalue 拷贝（数组退化、const 去除）；以前要写 `std::decay_t<decltype(x)>(x)` 或包装模板，`auto(x)` 给出惯用写法。
- **用例**：`case.cpp` 覆盖 `auto(arr)`（int[3]→int*）、`auto(ci)`（const int→int）、`auto{x}` 花括号形式、`auto(rx)` 引用拷贝、`auto("hello")`（const char[6]→const char*），并 static_assert 类型。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_rc=0，三方输出相同（md5 a8325fe8b844cacdafc9e93ab63a664d，`a=1,2,3 b=7 c=41 d=42 x=41 e=hello`）。
- **反例**：`ext_auto_brace_two.cpp`（`auto{1,2}` 多元素）：gcc_cc=1 clang_cc=1 ftlc_cc=1（三方均拒）。
- **FTM**：`__cpp_auto_cast=202110L`，ftlc=gcc=clang。
- **判定：支持**。
