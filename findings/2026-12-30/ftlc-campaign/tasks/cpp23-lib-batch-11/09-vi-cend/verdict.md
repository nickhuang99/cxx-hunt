# 09-vi-cend — 判定: DIFF

**特性**：std::ranges::view_interface<D>::cend()（C++23）。**paper**：P0896R4/P2325R3 (C++23 addition)。
**文档**：本地 cppreference cpp/ranges/view_interface/cend.html ; ISO [range.view.interface]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：default constant-end accessor for derived views: returns ranges::cend(static_cast<const D&>(*this))。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: gcc=clang=0 run=0 (cend=1 cend_const=1 val=3 sub=2 n=3, md5 25960a11…); ftlc error `no member function named 'cend' in 'MyView'` (same root cause as 08: __ftl_view_iface lacks cbegin/cend); repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
