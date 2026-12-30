# 03-elements-of — 判定: DIFF

**特性**：std::ranges::elements_of（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/ranges/elements_of.html（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/）；为什么引入：tag to pass a range as a sequence of elements。
**环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头（/usr/include/c++/11 头缺 C++23 ranges 新增，记录为 clang_c++11hdr 列，仅作对照）。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测 / 判定依据**：ftlc cc=1 `error: use of undeclared identifier 'ranges'` / `expected a type` for std::ranges::elements_of<T>; gcc=clang cc=0 run=0 md5 89779b428a67fa0f336bf7689fb65808 "1456789 n=7". Only the std::ranges::elements_of name is missing — co_yield std::ranges::elements_of(r) inside std::generator works in ftlc (probe_generator_elements_of.cpp 3-way identical). The type exists in ftlc prelude as __ranges_elements_of (coroutine.hpp:330); naming it as a std name is not wired (no __ranges_elements_of alias in ranges.hpp). -> min/repro_elements_of_min.cpp, dedup-search.txt, issue-draft.md.

**DIFF 材料**：最小复现（`min/repro_*.cpp` 或 `probe_*.cpp`）、GitHub 查重记录 `dedup-search.txt`、`issue-draft.md`。

**判定：DIFF**
