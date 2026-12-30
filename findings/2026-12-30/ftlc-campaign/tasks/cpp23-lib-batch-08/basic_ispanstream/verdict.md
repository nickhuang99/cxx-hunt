# basic_ispanstream — 判定: 支持

**特性**：P0448R4「basic_ispanstream」（C++23）
**为什么引入**：basic_ispanstream/basic_ospanstream 把 span 固定缓冲包装成 istream/ostream（spanstream 的输入/输出半）；cppreference `cpp/io/basic_ispanstream`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `ispanstream` 别名 `static_assert`；从 `string_view` 读 `int/double/string` 并检查 `eof()`；从 `span<char>` 读两字符并读 `span().size()` 边界。

**三方**：cc 全 0、run_rc 全 0、md5 3d99fc954e2ae75998cbe00dec4e8621 相同（`42 3.5 word 1|ab 3|`）。

**判定：支持**
