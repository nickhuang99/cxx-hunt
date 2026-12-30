# 06-ranges-stride-view — 判定: DIFF

**特性**：std::ranges::stride_view<V> class template (nameable type)（C++23）。**paper**：P1899R3。
**文档**：本地 cppreference ISO [range.stride.view] ; cpp/ranges/stride_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：stride_view is a public class template in std::ranges (adaptors are specified in terms of it)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: views::stride works 3-way (base=8 stride=3: 0 3 6 size=3, md5 ae04e2ec…); DIFF: naming `std::ranges::stride_view<RV>` -> ftlc `use of undeclared identifier 'ranges'` (ftlc keeps it internal as `__stride_view`, ranges.hpp:916); same class as open #1366 (elements_of not nameable); repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
