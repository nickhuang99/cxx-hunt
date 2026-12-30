# println — 判定: 支持

**特性**：P2093R14「println」（C++23）
**为什么引入**：std::println 在 std::print 之后追加换行；无参数调用只输出换行；cppreference `cpp/io/println`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 无参 `println()` 只写换行、`println("{} {}", 1, "two")`、`println("{}", std::string)`。

**三方**：cc 全 0、run_rc 全 0、md5 ae153a47b3bdda23fe54a5cb2e367e87 相同（`no-args newline|1 two|str|`）。

**判定：支持**
