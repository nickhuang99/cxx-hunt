# basic_stacktrace — 判定: DIFF

**特性**：P0881R7P2301R1「basic_stacktrace」（C++23）
**为什么引入**：basic_stacktrace 是栈回溯序列（contiguous range of stacktrace_entry），支持迭代/operator[]/to_string；cppreference `cpp/utility/basic_stacktrace`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `stacktrace::current()` 的 `size()>=1`、`begin()!=end()`、`to_string(st)` 非空；打印 `size>=1/nonzero/begin_eq_end/fmt_len>0`。

**三方**：cc 全 0、run_rc 全 0。gcc=clang 输出 `size>=1=1 nonzero=1 begin_eq_end=0|fmt_len>0=1|`（md5 00029641e53275a222daea6d9b551bb4）；ftlc 输出 `size>=1=0 nonzero=0 begin_eq_end=1|fmt_len>0=1|`（md5 c767c055be8d30175ca2c115fd981816）。

**判定：DIFF — ftlc 的 `current()` 返回空 stacktrace**（与 stacktrace_entry 同根因）。
**查重**：GitHub `repo:rysana-os/ftlc stacktrace` → **#1239**（exact match）、#1251（format 编译失败，不同）、#701（FTM）。→ **known #1239, no new issue**。

**判定：DIFF**
