# 11-chunk-iterator-operator-cmp — 判定: DIFF

**特性**：operator==,operator<=> (chunk_view::iterator)（C++23）。**paper**：P2442R1。**page**：`ranges/chunk view/iterator/operator cmp`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：iterator comparisons for forward_range chunk_view::iterator (== and relational from <, plus operator<=> for random access)
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 47b09c40d7e8a4e0049483744b71cf81 | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1~end_eq=1~` |
| clang 23.1.7 | 0 | 0 | 47b09c40d7e8a4e0049483744b71cf81 | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1~end_eq=1~` |
| ftlc 0.5.5 | 1 | NR | none | `` |

**判定依据**：ftlc cc=1：`a <=> c` 报 `invalid operands '__subrange_view<int*, false>' and '__subrange_view<int*, false>' to binary 'operator<'`（[range.chunk.fwd.iter] (6) 要求 `operator<=>`，requires random_access_range<Base> && three_way_comparable<iterator_t<Base>>；ftlc 的 `__stride_it` (=`__chunk_it`, ranges.hpp:849-915) 只有 `operator<` + `__FTL_REL_FROM_LT` 合成 `>`/`<=`/`>=`，没有 `operator<=>`；同时 ftlc 把 `<=>` 错误地回退到对解引用值 `__subrange_view` 的 `<`，报错点指向 value_type 而非迭代器）。其余 6 个比较符（==/!=/</>/<=/>=）在 ftlc 均正常（probe_spaceship.cpp 单测 `<=>` 复现）。gcc/clang cc=0 输出 `eq=0 ne=1 lt=1 gt=1 le=1 ge=0 / cmp=-1 / end_eq=1`。查重：`chunk spaceship`→0、`chunk_view operator`→2（#1399/#1522，均无关）、`three_way_comparable`→2（#1404/#1392，queue/lex_compare，无关）。→ 新 issue 候选（issue-draft.md），min/repro_chunk_iter_spaceship.cpp。

**DIFF 材料**：最小复现 `min/repro_*.cpp`、GitHub 查重 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
