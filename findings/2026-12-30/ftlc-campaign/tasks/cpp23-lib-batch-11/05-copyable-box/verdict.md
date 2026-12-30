# 05-copyable-box — 判定: 支持

**特性**：copyable-box (until C++23) / movable-box (since C++23) exposition-only wrapper（C++23）。**paper**：P2494R2。
**文档**：本地 cppreference cpp/ranges/copyable_wrapper.html ; ISO [range.move.wrap]（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：range adaptors must be copyable/movable even if the stored predicate is only copyable or only movable; the box augments assignability。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；views::repeat over a move-only value (movable-box<T> only needs move_constructible) + views::filter with copyable lambda; type asserts move_constructible && !copy_constructible; __cpp_lib_ranges=201911L ftlc (known #701)。

**判定：支持**
