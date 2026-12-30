# p0487r1-istream-extract-charptr — 支持

**feature**：Fixing operator>>(basic_istream&, CharT*) · **paper**：P0487R1
- **规范/为什么引入**：cppreference `istream/operator_gtgt.html` + P0487R1 / LWG 2497: extraction into a CharT* buffer reads at most n-1 chars + NUL and sets failbit only when the buffer is not filled and no chars could be read (fixes the C++17 maxwidth bug).
- **用例**：`case.cpp`: `istringstream("hello world") >> char buf[6] ` -> "hello", rest "world" no fail; exact-fill "abcde" -> fail=0; empty stream -> failbit; wide `wistringstream >> wchar_t[5]`.
- **实测**：three-way identical: cc=0, run_rc=0, md5 a2adc9cf06711d4bb464f12e1a4194a4.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
