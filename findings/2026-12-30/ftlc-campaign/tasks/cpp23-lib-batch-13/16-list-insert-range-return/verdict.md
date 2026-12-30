# 16-list-insert-range-return — 判定: 支持

**特性**：list::insert_range 返回值与迭代器稳定性（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/list/insert_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：规范保证不使任何迭代器/引用失效，且返回指向首个插入元素的迭代器（空 range 返回 pos）。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=a835675ac23b07ec0031a49a3f10a7b0；返回首元素；既有迭代器中段插入后仍指向 20；begin()/end() 插入；空 range 返回 pos（*ret==1）；三方 cc=0 run=0 同输出。

**判定：支持**
