# 13-chunk-inner-iterator — 判定: DIFF

**特性**：std::ranges::chunk_view<V>::inner-iterator (input-only base)（C++23）。**paper**：P2442R1。
**文档**：本地 cppreference cpp/ranges/chunk_view/inner_iterator.html ; ISO [range.chunk.inner.iter]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：inner-iterator for an input-only base: input_iterator over the current chunk, compares against default_sentinel。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: gcc=clang=0 run=0 `[AB][EF][IJ] n=3 len: 3 3 1` (md5 dce41ebf…); DIFF: ftlc rejects `it != std::default_sentinel` for the inner iterator (`invalid operands '__ftl_in_inner_it<...>' and 'std::default_sentinel_t' to binary 'operator!='`); ranges.hpp:1481-1507 __ftl_in_inner_it has no default_sentinel overload (and inner block end() is not default_sentinel); repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
