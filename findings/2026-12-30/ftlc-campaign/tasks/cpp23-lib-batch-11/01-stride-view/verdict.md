# 01-stride-view — 判定: 支持

**特性**：std::ranges::views::stride / stride_view (adaptor)（C++23）。**paper**：P1899R3。
**文档**：本地 cppreference cpp/ranges/stride_view.html ; ISO [range.stride]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：take every N-th element of a range as a view (without an index loop)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；stride(3)/stride(1)/stride>size/empty/iota|stride|transform compose; size, operator[], back, end-begin, random_access+sized_range asserts; __cpp_lib_ranges_stride=202207L all 3。

**判定：支持**
