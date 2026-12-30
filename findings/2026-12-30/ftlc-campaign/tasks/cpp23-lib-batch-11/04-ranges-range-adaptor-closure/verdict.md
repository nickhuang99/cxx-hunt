# 04-ranges-range-adaptor-closure — 判定: DIFF

**特性**：std::ranges::range_adaptor_closure<D> class template constraints（C++23）。**paper**：P2387R3。
**文档**：本地 cppreference cpp/ranges/range_adaptor_closure.html ; ISO ranges.syn [range.adaptor.object] (`template<class D> requires is_class_v<D> && same_as<D, remove_cv_t<D>>`)（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：the helper base template only accepts an unqualified class type D; cv-qualified/non-class D must be ill-formed。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=1；case: positive path 3-way identical (ok 1 0 0 n=1, md5 f185efb4…); DIFF: `std::ranges::range_adaptor_closure<const Cl>` and `<int>` well-formed in ftlc (ftlc=0) vs gcc=clang=1 -> repro_min.cpp + issue-draft.md; ftlc defines it as an unconstrained `template<class D> struct __ranges_range_adaptor_closure` (ranges.hpp:2128)。

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。
