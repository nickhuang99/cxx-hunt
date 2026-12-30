# 09-join-with-view — 判定: DIFF

**特性**：views::join_with / join_with_view（C++23）。**paper**：P2441R2。
**文档**：本地 cppreference cpp/ranges/join_with_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：join range of ranges with a separator。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：main case 3-way cc=0 run=0 same md5 10ac6bf7dcd11463300c6566632624c7 "[ab-cd-ef] n=5 s2=x--y s3=a,b,c". DIFF (probe_join_with_view_concept.cpp / min/repro_join_with_view_concept.cpp): std::ranges::view<decltype(vv|views::join_with(0))> ftlc=0 vs gcc=clang=1 (and taking it as std::ranges::view auto fails in ftlc) -> known #803 (open), no new issue. __cpp_lib_ranges_join_with=202202L all 3.

**DIFF 材料**：最小复现（`min/repro_*.cpp` 或 `probe_*.cpp`）、GitHub 查重记录 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
