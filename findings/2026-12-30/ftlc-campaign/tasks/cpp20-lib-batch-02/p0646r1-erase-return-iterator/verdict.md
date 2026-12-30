# p0646r1-erase-return-iterator — 支持

**feature**：Improving the return value of erase-like algorithms · **paper**：P0646R1
- **规范/为什么引入**：P0646R1: `erase()`/`erase_if`-style container erase return the iterator following the erased range (and `std::remove` returns the new end) so the erase-remove idiom can be chained.
- **用例**：`case.cpp`: `v.erase(std::remove(...), v.end())` returns iterator for vector/string/list, `std::unique` returning new end.
- **实测**：three-way identical: cc=0, run_rc=0, md5 38a45d19c62b76e64219058a340b4e86.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
