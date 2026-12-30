# 07-repeat-view — 判定: 支持

**特性**：views::repeat / repeat_view（C++23）。**paper**：P2474R2。
**文档**：本地 cppreference cpp/ranges/repeat_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：repeat a value N times as a view。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 4755d0a14e0fccc52a7e261e225644f6 "3 777 9999 abab 0 1 1"; bounded repeat(7,3) sized+random_access+common, unbounded repeat(9)|take(4), string repeat, repeat(1,0) empty; probe_repeat_nd.cpp non-default-constructible struct 3-way identical; __cpp_lib_ranges_repeat=202207L all 3.

**判定：支持**
