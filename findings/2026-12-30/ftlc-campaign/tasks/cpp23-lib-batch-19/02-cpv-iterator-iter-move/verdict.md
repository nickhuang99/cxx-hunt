# 02-cpv-iterator-iter-move — 判定: 支持

**特性**：iter_move (cartesian_product_view::iterator)（C++23）。**paper**：P2374R4/P2540R1。**page**：`ranges/cartesian product view/iterator/iter move`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：customization point applying ranges::iter_move to each stored iterator → tuple of moved-to values ([range.cartesian.iterator])
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a4912c46e5b02b09eb66955fe620215f | `moved=aa,1 orig_empty=0~still=aa~` |
| clang 23.1.7 | 0 | 0 | a4912c46e5b02b09eb66955fe620215f | `moved=aa,1 orig_empty=0~still=aa~` |
| ftlc 0.5.5 | 0 | 0 | a4912c46e5b02b09eb66955fe620215f | `moved=aa,1 orig_empty=0~still=aa~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 a4912c46e5b02b09eb66955fe620215f）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**判定：支持**
