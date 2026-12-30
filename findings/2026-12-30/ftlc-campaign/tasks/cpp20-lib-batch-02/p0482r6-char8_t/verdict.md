# p0482r6-char8_t — 支持

**feature**：Library support for char8_t · **paper**：P0482R6
- **规范/为什么引入**：cppreference `string/basic_string.html` + P0482R6: `char8_t`, `u8string`, `u8string_view`, `u8` literals, `__cpp_char8_t` / `__cpp_lib_char8_t`.
- **用例**：`case.cpp`: `u8'A'`, `std::u8string u8"h\u00e9llo"` (UTF-8 byte sequence 68,c3,a9,6c,6c,6f), `u8string_view`, append, `underlying_type` of enum with char8_t base, prints `__cpp_char8_t` and `__cpp_lib_char8_t`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 cf75b81db5462cd4f67ea0e1fbfe27e9 (`macro=202207 lib=201907`).
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
