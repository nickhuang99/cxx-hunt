# 17-list-append-range-generic — 判定: 支持

**特性**：list::append_range 泛参（单遍 input_range + 类型转换）（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/list/append_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：container-compatible-range 允许 input_range 与可转换元素类型。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=b0f689b484660524a1459d068bb783bb；单遍 range + transform_view(x*2) + 空 range；三方 cc=0 run=0 同输出 n=5: 1 2 3 10 12。

**判定：支持**
