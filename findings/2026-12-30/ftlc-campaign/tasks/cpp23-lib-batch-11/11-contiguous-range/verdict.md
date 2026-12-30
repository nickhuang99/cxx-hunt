# 11-contiguous-range — 判定: DIFF

**特性**：std::ranges::contiguous_range concept（C++23）。**paper**：P0896R4 (C++20)。
**文档**：本地 cppreference cpp/ranges/contiguous_range.html ; ISO [range.concept]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：a range whose iterator is contiguous_iterator (data() gives a pointer to an array of element type)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: gcc=clang=0 run=0 `ok 1 1 0` (md5 5cf9a8b6…); DIFF: ftlc evaluates `std::ranges::contiguous_range<std::vector<bool>>` == true (also contiguous_iterator<vector<bool>::iterator>==true, *it yields a plain bool) while gcc/clang = false (vector<bool> is a bit proxy, not contiguous) -> ftlc's vector<bool> is not a bitset specialization so it has no proxy reference; repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
