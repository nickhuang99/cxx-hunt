# 13-rend-crend — DIFF（known #32 同根因，0.5.6 修，0.5.5 未修）

**feature**：std::rend / std::crend · **std**：C++14（[iterator.range]）· **page**：iterator/rend
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/rend.html`；rend/crend 是反向范围的尾后迭代器（自由函数，C++14 加入）。
- **用例**：`case.cpp`：vector/数组 rend/crend、distance(rend-rbegin)=3、rend(arr).base()==arr、类型断言。
- **三方实测**：`case.cpp` gcc=clang cc=0/run=0 md5 `84bee24bcef54b3600510d786d41f5d2`；ftlc cc=0/run=0 md5 `b76444d3ff2638f04b112a006500f27c`，差异 `ta=0 tre=0`（gcc/clang 均 1；`crend`/`rend` 数组返回 `__ftl_rev<int>` 非 `std::reverse_iterator<int*>`）。
- **DIFF**：`min_rend_array_type.cpp` / `min_crend_array_type.cpp` gcc=clang cc=0，ftlc cc=1（static_assert 失败）。
- **查重**：GitHub `rysana-os/ftlc`「reverse_iterator」「rend array」→ **#32**（closed，0.5.6 已修）；#1389（ranges::rend，不同）。docs/differences.md:87 → **known #32, no new issue**。
- **0.5.6 stage1 实测**：两个 min repro cc=0（已修）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
