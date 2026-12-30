# 12-list-insert-range — 判定: 支持

**特性**：std::list::insert_range（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/list/insert_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：在任意位置插入 range 并返回指向首个插入元素的迭代器（空 range 返回 pos）。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=beb2430ef4b34a5f8cdf0ef636538a81；cppreference 例 list{1,2,3,4} 在 next(begin,2) 插 {-1,-2,-3} → 返回首元素 -1、顺序正确；空 range 返回 pos；在 end() 插入；三方 cc=0 run=0 同输出。

**判定：支持**
