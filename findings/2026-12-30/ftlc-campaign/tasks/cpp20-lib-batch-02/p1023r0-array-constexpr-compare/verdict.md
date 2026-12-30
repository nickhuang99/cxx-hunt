# p1023r0-array-constexpr-compare — 支持

**feature**：constexpr comparison operators for std::array · **paper**：P1023R0
- **规范/为什么引入**：cppreference `container/array/operator_cmp.html` + P1023R0: `operator==,!=,<,<=,>,>=` on `std::array` are constexpr (and constexpr `fill` et al.).
- **用例**：`case.cpp`: constexpr `std::array<int,3>` a==c, a<b, a!=b, a<=c asserted by static_assert, plus runtime values.
- **实测**：three-way identical: cc=0, run_rc=0, md5 df281dd448f1b502040654ff24a10046.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
