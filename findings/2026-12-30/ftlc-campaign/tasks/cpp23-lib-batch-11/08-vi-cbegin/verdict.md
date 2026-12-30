# 08-vi-cbegin — 判定: DIFF

**特性**：std::ranges::view_interface<D>::cbegin()（C++23）。**paper**：P0896R4/P2325R3 (C++23 addition)。
**文档**：本地 cppreference cpp/ranges/view_interface/cbegin.html ; ISO [range.view.interface]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：default constant-begin accessor for derived views: returns ranges::cbegin(static_cast<const D&>(*this))。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: gcc=clang=0 run=0 (cbegin=1 type_ok=1 const_cbegin=1 subrange=5 n=3, md5 cf920614…); ftlc error `no member function named 'cbegin' in 'MyView'` (ftlc's view_interface __ftl_view_iface ranges.hpp:2062-2094 has empty/front/size/data/back/operator[] but no cbegin/cend); repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
