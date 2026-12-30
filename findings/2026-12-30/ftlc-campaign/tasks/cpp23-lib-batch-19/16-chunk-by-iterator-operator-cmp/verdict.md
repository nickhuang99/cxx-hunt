# 16-chunk-by-iterator-operator-cmp — 判定: 支持

**特性**：operator== (chunk_by_view::iterator)（C++23）。**paper**：P2443R1。**page**：`ranges/chunk by view/iterator/operator cmp`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：chunk_by_view::iterator comparison against another iterator / default_sentinel (current_==next_)
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | ce9718ba256782bffa3636a3b14e5093 | `eq=0 ne=1~sent_eq=0 last=1~n=4 end_sent=1~` |
| clang 23.1.7 | 0 | 0 | ce9718ba256782bffa3636a3b14e5093 | `eq=0 ne=1~sent_eq=0 last=1~n=4 end_sent=1~` |
| ftlc 0.5.5 | 0 | 0 | ce9718ba256782bffa3636a3b14e5093 | `eq=0 ne=1~sent_eq=0 last=1~n=4 end_sent=1~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 ce9718ba256782bffa3636a3b14e5093）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**判定：支持**
