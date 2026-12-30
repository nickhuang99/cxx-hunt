# 05-chunk-inner-iterator-base — 判定: DIFF

**特性**：base (chunk_view::inner-iterator)（C++23）。**paper**：P2442R1。**page**：`ranges/chunk view/inner iterator/base`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：returns the underlying iterator to the current element in the chunk ([range.chunk.inner.iter])
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 57518da2c1b5c73878f9a16fcccfeb3e | `base=A~after=B base=B~` |
| clang 23.1.7 | 0 | 0 | 57518da2c1b5c73878f9a16fcccfeb3e | `base=A~after=B base=B~` |
| ftlc 0.5.5 | 1 | NR | none | `` |

**判定依据**：ftlc cc=1：`no member function named 'base' in '__ftl_in_inner_it<...>'`（[range.chunk.inner.iter] 要求 `constexpr const iterator_t<V>& base() const &`；ftlc 的输入区间内迭代器 `__ftl_in_inner_it` (ranges.hpp:1481-1507) 未实现 base()，forward 分支的 `__stride_it::base()` 才有）。gcc/clang cc=0 输出 `base=A~after=B base=B`。查重：`chunk inner base`→只有 #1368/#1399（common_range / default_sentinel 比较，不同缺陷）；`inner-iterator`→0；同族 #1521（enumerate_view::iterator 缺 base()）但不同类。→ 新 issue 候选（issue-draft.md），min/repro_chunk_inner_base_min.cpp。

**DIFF 材料**：最小复现 `min/repro_*.cpp`、GitHub 查重 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
