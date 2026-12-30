# 15-std-literals — 支持

**feature**：std::literals（inline namespace）· **paper**：N3642（chrono/string UDL）/ N3779（complex）· **std**：C++14（[namespace.std] / [chrono.literals] / [string.literals]）· **page**：symbol index/literals
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/symbol_index/literals.html`、`language/user_literal.html`；std::literals 把 chrono_literals/string_literals/complex_literals 等 UDL 命名空间集中（inline namespace），一次 `using namespace std::literals` 即可使用所有字面量。
- **用例**：`case.cpp`：`using namespace std::literals;` 后 2h/1500ms/1s+500ms、`"hi"s+"!"s`、`L"w"s`、`2.0i`、`3.0if`。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `a92635eb2d301285fefa0ddb9c03cb93` 三方一致 → **支持**。
- **探针**：`neg_unknown_literal.cpp`（未声明后缀 `"abc"_x`）三方 cc=1 都拒。
- **备注**：FTM `__cpp_lib_complex_udls` 201309L 三方一致；`__cpp_lib_chrono_udls`/`__cpp_lib_string_udls` 在 ftlc 未定义（gcc/clang 有）= known #701。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
