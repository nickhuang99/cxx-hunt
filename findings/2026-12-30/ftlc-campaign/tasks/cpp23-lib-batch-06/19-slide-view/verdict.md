# 19-slide-view — 判定: 支持

**特性**：views::slide / slide_view（C++23）。**paper**：P2442R1。
**文档**：本地 cppreference cpp/ranges/slide_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：sliding window of width N。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：3-way cc=0 run=0, same stdout md5 5947c7f2fe5817035f284924a50052b6 "slide=3: 123,234,345,| s1=5 s9=1 w1=[2,3,4] wide=1 01;12;23;34;"; slide(1), slide(>len) empty, random access window, iota; __cpp_lib_ranges_slide=202202L all 3.

**判定：支持**
