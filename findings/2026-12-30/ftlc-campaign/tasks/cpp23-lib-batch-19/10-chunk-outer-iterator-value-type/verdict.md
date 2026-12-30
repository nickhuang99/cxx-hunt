# 10-chunk-outer-iterator-value-type — 判定: 支持

**特性**：value_type (chunk_view::outer-iterator)（C++23）。**paper**：P2442R1。**page**：`ranges/chunk view/outer iterator/value type`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：value_type of outer-iterator: a view_interface over one chunk, begin()/end() yield the input inner-iterator
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 13988c1552187b475c49deaf48cf617a | `has_begin=1 has_end=1~ABCD n=4~` |
| clang 23.1.7 | 0 | 0 | 13988c1552187b475c49deaf48cf617a | `has_begin=1 has_end=1~ABCD n=4~` |
| ftlc 0.5.5 | 0 | 0 | 13988c1552187b475c49deaf48cf617a | `has_begin=1 has_end=1~ABCD n=4~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 13988c1552187b475c49deaf48cf617a）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**附注**：输入区间 chunk（istream_view | chunk）在 ftlc 走 `__ftl_in_*` 内部实现，本成员三方一致；其 `default_sentinel` 比较缺失为 known #1399、缺 `base()` 见本批 05 的 DIFF。

**判定：支持**
