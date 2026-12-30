# 03-span — 判定: DIFF

**特性**：std::span C++23 新增成员类型/成员函数：const_iterator / const_reverse_iterator（= std::const_iterator<iterator>）与 cbegin/cend/crbegin/crend（C++23）。**paper**：P1391R4 (span) + LWG 3653/3949。
**文档**：本地 cppreference cpp/container/span.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：C++23 给 span 补 const_iterator/const_reverse_iterator 别名（std::const_iterator<iterator>）与 cbegin/cend/crbegin/crend，使 const 语境可读。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc=clang=0 run=0 md5=72a312cd…; DIFF: std::span<int>::const_iterator is const int*, not std::const_iterator<span<int>::iterator> (ftlc format.hpp:1028) -> repro_min.cpp prints same_ci=0/same_cri=0 vs gcc/clang 1; KNOWN #650 (open) -> no new issue

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
