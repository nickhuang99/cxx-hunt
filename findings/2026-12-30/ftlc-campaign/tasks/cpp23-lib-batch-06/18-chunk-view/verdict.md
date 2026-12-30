# 18-chunk-view — 判定: DIFF

**特性**：views::chunk / chunk_view（C++23）。**paper**：P2442R1。
**文档**：本地 cppreference cpp/ranges/chunk_view.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：split range into N-sized blocks。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：main case 3-way cc=0 run=0 same md5 7a633c291d0f033b8b6d85b75c05ed82 "chunk=3: 123,456,7,| lastsz=1 first=3 02;4;| one=1". Two DIFFs on model traits: (a) chunk over filter (non-common forward base) common_range ftlc=1 vs gcc=clang=0 (min/repro_chunk_common_range.cpp) — [range.chunk.view.fwd] end() returns default_sentinel when base is not common/sized; prelude ranges.hpp:1440-1446 always returns __chunk_it; (b) inner block of chunk over std::list (bidirectional) sized_range ftlc=1 vs gcc=clang=0 (min/repro_chunk_inner_sized.cpp) — [range.chunk.fwd.iter] value_type = views::take(subrange(current_,end_),n_) is unsized. __cpp_lib_ranges_chunk=202202L all 3. -> dedup-search.txt, issue-draft.md.

**DIFF 材料**：最小复现（`min/repro_*.cpp` 或 `probe_*.cpp`）、GitHub 查重记录 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
