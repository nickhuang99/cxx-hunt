# basic_ospanstream — 判定: 支持

**特性**：P0448R4「basic_ospanstream」（C++23）
**为什么引入**：basic_ospanstream 把 span 固定缓冲包装成 ostream，并在写满时进入 fail 状态；cppreference `cpp/io/basic_ospanstream`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `ospanstream` 别名 `static_assert`；写 `"12345 67"` 到 8 字节 span，`span()` 取回结果与 `fail()/eof()`；再超写一次验证截断 + fail 置位。

**三方**：cc 全 0、run_rc 全 0、md5 8a3060f319fdb52e32a4e6bc79c430eb 相同（`[12345 67] n=8 fail=0 eof=0|after-overflow fail=1 n=8|`）。

**判定：支持**
