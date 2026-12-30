# p0758r1-is_convertible — 支持

**feature**：std::is_convertible (destruction as part of the conversion) · **paper**：P0758R1
- **规范/为什么引入**：cppreference `types/is_convertible.html` + P0758R1: destruction of the conversion result counts as part of the conversion, so `is_convertible_v<int, T>` is false when T's destructor is deleted or inaccessible; also defines `is_nothrow_convertible`.
- **用例**：`case.cpp`: types with deleted destructor / private destructor / normal public destructor, plus the cppreference example checks (B*->A*, D->C, string/string_view), and prints `__cpp_lib_is_nothrow_convertible`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 a2ef8b0e3f7b5c95204c0fd7abd9e76f (`10011|10010|201806|`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
