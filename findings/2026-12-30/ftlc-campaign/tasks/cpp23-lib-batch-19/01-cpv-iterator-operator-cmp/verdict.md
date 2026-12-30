# 01-cpv-iterator-operator-cmp — 判定: DIFF

**特性**：operator==, operator<=> (cartesian_product_view::iterator)（C++23）。**paper**：P2374R4/P2540R1。**page**：`ranges/cartesian product view/iterator/operator cmp`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：cartesian_product_view::iterator operator==(iter, default_sentinel_t) / operator<=> ([range.cartesian.iterator], P2374R4+P2540R1)
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 94e9c5e3547878ea7dcde2c46f240141 | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1 k_gt_j=1~n=4 beg_eq_sent=0~one=7 s_one=1 s_2x2=1~` |
| clang 23.1.7 | 0 | 0 | 94e9c5e3547878ea7dcde2c46f240141 | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1 k_gt_j=1~n=4 beg_eq_sent=0~one=7 s_one=1 s_2x2=1~` |
| ftlc 0.5.5 | 1 | NR | none | `` |

**判定依据**：ftlc cc=1：`invalid operands '__cprod_it<int*, char*>' and 'std::default_sentinel_t' to binary 'operator!='`（[range.cartesian.iterator] 要求 `operator==(const iterator&, default_sentinel_t)`；ftlc 的 `__cprod_it` (ranges.hpp:1242-1303) 只有 iterator-vs-iterator `==`/`!=`，没有 default_sentinel 重载）。gcc/clang cc=0 且输出一致（n=4 …）。查重：`cartesian_product default_sentinel`→0、`cprod_it`→0、`cartesian_product_view iterator`→0；相近但不同根因：#1397（cartesian_product_view 类模板不可命名）、#804（input cpv 被消费两次）。→ 新 issue 候选（issue-draft.md），min/repro_cpv_sentinel.cpp。

**DIFF 材料**：最小复现 `min/repro_*.cpp`、GitHub 查重 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
