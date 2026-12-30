# basic_spanstream — 判定: 支持

**特性**：P0448R4「basic_spanstream」（C++23）
**为什么引入**：basic_spanstream 把 span 固定缓冲包装成 iostream（读写共用同一缓冲）；cppreference `cpp/io/basic_spanstream`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 三个别名 `static_assert`（spanstream / wspanstream / is_base_of<iostream>）；写入后 `seekg(0)` 读回 `string`+`int`；`swap` 交换两个不同大小缓冲的流并验证 `span().size()`。

**三方**：cc 全 0、run_rc 全 0、md5 0fcafe72343ec9c9fa0ca172fcc1a56a 相同（`abc 123 n=7|swapped=0|`）。
（`std::spanstream t;` 默认构造三方都拒 —— 该类没有默认构造函数，属正例边界，已改写为带缓冲构造。）

**判定：支持**
