# 02-vector-append-range-generic — 判定: 支持

**特性**：append_range 泛参 container-compatible-range<T>（input_range + convertible_to）（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/vector/append_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：约束是 input_range 而非 forward range：单遍 range 与转换型 range 也能用。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=0a67904b6da2bfc1e724de030aed568d；transform_view(int←long)、自写单遍 input range、views::empty；三方 cc=0 run=0 同输出 n=6: 1 11 21 7 8 9。

**判定：支持**
