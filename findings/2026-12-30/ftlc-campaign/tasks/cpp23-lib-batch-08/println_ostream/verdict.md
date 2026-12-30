# println_ostream — 判定: 支持

**特性**：P2093R14「println_ostream」（C++23）
**为什么引入**：std::println(ostream&, ...) 写入 ostream 并追加换行；无格式串重载只写换行；cppreference `cpp/io/basic_ostream/println`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `println(os, "l {} {}", 1, 2.5)`、`println(os)`（只换行）、`println(os, "{}", "tail")`；结果长度 14。

**三方**：cc 全 0、run_rc 全 0、md5 d464e8fac70f441c4a9c1acb3f90abc1 相同。

**判定：支持**
