# 06-dextents — 判定: 支持

**特性**：std::dextents<IndexType, Rank> 全动态 extents 别名（C++23）。**paper**：P0009R18。
**文档**：本地 cppreference cpp/container/mdspan/extents.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：全动态 extents 的简写别名，避免写 N 个 std::dynamic_extent。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=056c83a4b94b5fba8c89ba979d891bf7；dextents<size_t,3>==extents<size_t,d,d,d> static_assert；构造/extent(r)/operator==；mdspan<int,dextents<size_t,3>> 元素访问 m[1,2,3]=23；rank-0 dextents；三方 cc=0 run=0 同输出。

**判定：支持**
