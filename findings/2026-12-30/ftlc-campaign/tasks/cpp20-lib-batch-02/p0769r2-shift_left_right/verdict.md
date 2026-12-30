# p0769r2-shift_left_right — 支持

**feature**：Add std::shift_left/right to <algorithm> · **paper**：P0769R2
- **规范/为什么引入**：cppreference `algorithm/shift_left.html` + P0769R2: `std::shift_left/right(first,last,n)` move elements in place and return the new end/beginning.
- **用例**：`case.cpp`: shift_left/shift_right on vector<int> and string, including n>=size (returns last/begin).
- **实测**：three-way identical: cc=0, run_rc=0, md5 a11c7505cb4d074f8482fb351219bf42.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
