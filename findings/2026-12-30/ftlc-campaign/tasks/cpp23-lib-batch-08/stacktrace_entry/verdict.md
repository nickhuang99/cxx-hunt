# stacktrace_entry — 判定: DIFF

**特性**：P0881R7P2301R1「stacktrace_entry」（C++23）
**为什么引入**：stacktrace_entry 表示栈回溯中的一帧，提供 description()/source_file()/source_line()；cppreference `cpp/utility/stacktrace_entry`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `stacktrace::current()` 非空 → 取 `st[0]` 检查 `description()` 非空、`source_file()` 长度、`source_line()`。打印非空标志位。

**三方**：cc 全 0；run_rc 全 0。gcc=clang 输出 `nonempty=1 has_line=0 name_len=0 file_len=4|`（md5 a7cd95d81d6c3f4b6d574dfe11267a27，两方逐字节相同）；ftlc 输出 `empty|`（st.empty() 为真，`st[0]` 根本取不到）。

**判定：DIFF — ftlc `<stacktrace>` 是空桩**（`current()` 返回空表）。
**查重**：GitHub `repo:rysana-os/ftlc stacktrace` → **#1239**（exact match：`ftlc <stacktrace> compiles but returns empty stub (size()==0)`）、#1251（相关但不同：format 编译失败）、#701（`__cpp_lib_stacktrace` 未定义）。→ **known #1239, no new issue**（见 issue-draft.md）。

**判定：DIFF**
