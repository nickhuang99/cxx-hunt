# 07-ranges-cartesian-product-view — 判定: DIFF

**特性**：std::ranges::cartesian_product_view<Vs...> class template (nameable type)（C++23）。**paper**：P2374R4 / P2540R1。
**文档**：本地 cppreference ISO [range.cartesian.view] ; cpp/ranges/cartesian_product_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：cartesian_product_view is a public class template in std::ranges with CTAD。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: views::cartesian_product works 3-way (size=4: (1,3)(1,4)(2,3)(2,4), md5 c27a5eb6…); DIFF: `std::ranges::cartesian_product_view v(a,b)` -> ftlc `use of undeclared identifier 'ranges'` (ftlc has only the adaptor-object factory, no named class); same class as #1366; repro_min.cpp。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
