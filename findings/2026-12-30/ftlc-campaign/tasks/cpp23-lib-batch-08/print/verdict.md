# print — 判定: 支持

**特性**：P2093R14「print」（C++23）
**为什么引入**：std::print 以 std::format 语法直接写 stdout，避免 iostream 的状态/本地化开销；cppreference `cpp/io/print`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `std::print` 写 string/字面量/int/`{:.2f}` double/char，并与 `std::format` 结果互证。

**三方**：cc 全 0、run_rc 全 0、md5 c5426bd5bc7ed6d23d11b7a811745c0c 相同（`x 42 3.14|s c|1+2|`）。
FTM: `__cpp_lib_print` ftlc 202207L vs gcc/clang 202406L → **known #701**。

**判定：支持**
