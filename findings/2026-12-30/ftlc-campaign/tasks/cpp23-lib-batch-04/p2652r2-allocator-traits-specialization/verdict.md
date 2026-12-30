# p2652r2-allocator-traits-specialization — 判定: 支持

**特性**：P2652R2「Disallowing user specialization of std::allocator_traits」（C++23）
**为什么引入**：禁止用户特化 `std::allocator_traits`（显式/偏特化）—— 标准把它定为 IFNDR（ill-formed, no diagnostic required），因为库实现可自由依赖其主模板。cppreference `memory/allocator_traits.html`「A program that declares an explicit or partial specialization of std::allocator_traits is ill-formed, no diagnostic required. (since C++23)」，[allocator.traits]。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：显式特化 `template<> struct std::allocator_traits<MyAlloc>` —— IFNDR，三方 cc=0、run_rc=0（均不诊断，符合 IFNDR 定义）。输出空，md5 d41d8cd98f00b204e9800998ecf8427e。

**反例 neg_partial_spec.cpp**：`template<class T> struct std::allocator_traits<MyAlloc> {}` —— gcc/clang/ftlc 均 cc=1（gcc/ftlc：`template parameters not deducible in partial specialization`；clang：`does not use any of its template parameters`）。
**判定：支持**（三方行为一致）。
