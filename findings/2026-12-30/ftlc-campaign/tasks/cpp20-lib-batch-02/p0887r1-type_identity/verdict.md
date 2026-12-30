# p0887r1-type_identity — 支持

**feature**：std::type_identity · **paper**：P0887R1
- **规范/为什么引入**：cppreference `types/type_identity.html` + P0887R1: helper to make a non-deduced context for template argument deduction.
- **用例**：`case.cpp`: `type_identity_t<T>` static_asserts, non-deduced context template `same<T>(type_identity_t<T>, T)`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 62c8025c21d216362c5ffedce6cdf113 (`1 42|`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
