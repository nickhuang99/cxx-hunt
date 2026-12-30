# 10-iota-view — 判定: 支持

**特性**：std::ranges::iota_view / views::iota (C++20 + P2325R3 / LWG4096)（C++23）。**paper**：P0896R4 / P2325R3。
**文档**：本地 cppreference cpp/ranges/iota_view.html ; ISO [range.iota]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：view of a generated integer sequence lo..hi (finite) or lo.. (infinite)。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；iota(1,6) + size + random_access/sized asserts + infinite iota|take(4) + empty iota(3,3) + char iota('a','d') + prev(end()); __cpp_lib_ranges=201911L ftlc vs 202302L gcc/clang (known #701)。

**判定：支持**
