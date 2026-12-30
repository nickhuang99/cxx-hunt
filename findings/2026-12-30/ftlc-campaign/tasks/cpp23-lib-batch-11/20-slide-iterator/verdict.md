# 20-slide-iterator — 判定: 支持

**特性**：std::ranges::slide_view<V>::iterator (slide-caches-first / caches-last / caches-nothing)（C++23）。**paper**：P2442R1。
**文档**：本地 cppreference cpp/ranges/slide_view/iterator.html ; ISO [range.slide.iterator]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：iterator of the sliding-window view; random-access for random-access bases, bidirectional for bidirectional bases。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；slide(3) over vector: size=3, [123][234][345], it[1][2]=4, end()-begin()=3; slide(2) over list: bidirectional_iterator + ++/--; __cpp_lib_ranges_slide=202202L all 3。

**判定：支持**
