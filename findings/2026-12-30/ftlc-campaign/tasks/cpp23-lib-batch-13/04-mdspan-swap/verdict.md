# 04-mdspan-swap — 判定: 支持

**特性**：std::swap(std::mdspan&, std::mdspan&)（hidden friend, ADL）（C++23）。**paper**：P0009R18。
**文档**：本地 cppreference cpp/container/mdspan/swap2.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：mdspan 是 (ptr,mapping,accessor) 值类型，只提供 ADL 可见的 hidden friend swap。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=9ce614c7f0c2ee07a3aa40b41190e0ca；2D mdspan<int,dextents<size_t,2>> 不同 shape 互换、noexcept(swap)=1、data_handle/extent 互换后可还原、operator[] 访问；三方 cc=0 run=0 同输出。

**判定：支持**
