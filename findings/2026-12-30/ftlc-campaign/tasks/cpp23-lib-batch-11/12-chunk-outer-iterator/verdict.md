# 12-chunk-outer-iterator — 判定: DIFF

**特性**：std::ranges::chunk_view<V>::outer-iterator (input-only base)（C++23）。**paper**：P2442R1。
**文档**：本地 cppreference cpp/ranges/chunk_view/outer_iterator.html ; ISO [range.chunk.outer.iter]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：outer-iterator for an input-only base: input_iterator, compares against default_sentinel。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: gcc=clang=0 run=0 `[ABCD] [EFGH] [IJ] n=3` (md5 f3c8e707…); DIFF: ftlc rejects `outer != std::default_sentinel` and `std::sentinel_for<std::default_sentinel_t, OI>` (`invalid operands '__ftl_in_outer_it<...>' and 'std::default_sentinel_t' to binary 'operator!='`); ranges.hpp:1509-1539 __ftl_in_outer_it has operator== with another outer iterator but no default_sentinel overload; repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
