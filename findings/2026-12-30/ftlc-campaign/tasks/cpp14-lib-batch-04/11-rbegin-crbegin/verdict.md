# 11-rbegin-crbegin — DIFF（known #32 同根因，0.5.6 修，0.5.5 未修）

**feature**：std::rbegin / std::crbegin · **std**：C++14（[iterator.range]）· **page**：iterator/rbegin
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/rbegin.html`；C++14 增加 rbegin/crbegin 自由函数（容器/数组/initializer_list 通用逆序遍历入口），crbegin 返回 const_reverse_iterator。
- **用例**：`case.cpp`：vector/crbegin/数组 rbegin/crbegin、reverse_iterator 类型断言（容器与数组的 rbegin 类型必须为 std::reverse_iterator<…>）、distance(rend-rbegin)、vector::reverse_iterator 类型。
- **三方实测**：`case.cpp` gcc=clang cc=0/run=0 md5 `f5337dd383ce68e04f5b27397245651c`；ftlc cc=0/run=0 md5 `5ab50136295c1c3f97b385f44ed21640`，差异 `ta=0 tb=0 tvi=0`（gcc/clang 均 1）。
- **DIFF**：`std::rbegin(int[3])` 返回 `__ftl_rev<int>` 而非 `std::reverse_iterator<int*>`；`crbegin` 返回 `__ftl_rev<int>` 而非 `reverse_iterator<const int*>`；`std::vector<int>::reverse_iterator` 是 `__ftl_rev<int>` 而非 `reverse_iterator<iterator>`。min repro：`min_rbegin_array_type.cpp`、`min_crbegin_array_type.cpp`、`min_vec_reverse_iterator_type.cpp`、`min_find_if_mix.cpp` 均 gcc=clang cc=0，ftlc cc=1。
- **查重**：GitHub `rysana-os/ftlc`「reverse_iterator」→ **#32**（closed；jrysana 2026-12-30 更新 0.5.6 已修）、#1389/#1388（ranges 自由函数，不同）；docs/differences.md:87 记载 `rbegin()` returns the container's own type, not std::reverse_iterator<iterator>。→ **known #32, no new issue**。
- **0.5.5 实测**：#32 的 find_if 最小例仍失败；0.5.6 stage1 `/mnt/sda2/clangdev/ftlc/versions/056-stage1-ftlc` 实测 4 个 min repro 全部 cc=0（已修）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
