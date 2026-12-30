# basic_spanbuf — 判定: 支持

**特性**：P0448R4「basic_spanbuf」（C++23）
**为什么引入**：basic_spanbuf 把一段固定 span 当作 streambuf 读写，零拷贝/无堆分配；cppreference `cpp/io/basic_spanbuf`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `spanbuf` 别名 `static_assert`；`span(sp)` 初始化底层缓冲、`sputn("hello",5)`、`span()` 取回；再读回 `sgetc/snextc/sgetc`（按语句序求值，避免实参求值顺序的不确定）；`swap`。

**三方**：cc 全 0、run_rc 全 0、md5 8a2189ba321ec787b2ccabda6e81590c 相同（`5 5 hello|49 50 50|`）。
FTM `__cpp_lib_spanstream 202106L` 三方相同。

**判定：支持**
