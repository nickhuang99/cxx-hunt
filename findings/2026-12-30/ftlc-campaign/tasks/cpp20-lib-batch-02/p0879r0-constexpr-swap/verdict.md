# p0879r0-constexpr-swap — 支持

**feature**：Constexpr for std::swap() and swap related functions · **paper**：P0879R0
- **规范/为什么引入**：cppreference `utility/swap.html` + P0879R0: makes `std::swap` (incl. array overload, `std::iter_swap`) usable in constant expressions.
- **用例**：`case.cpp`: constexpr functions using `std::swap` on int[3], `std::array<int,3>`, and two int lvalues, all asserted by `static_assert` at compile time.
- **实测**：three-way identical: cc=0, run_rc=0, md5 ba12cbb04ee42fc95f8987aa4d97332e (`461 10 43|`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
