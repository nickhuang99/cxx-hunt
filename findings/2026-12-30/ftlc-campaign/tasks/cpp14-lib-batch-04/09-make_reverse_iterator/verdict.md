# 09-make_reverse_iterator — DIFF（与 known #32 同根因，已关；0.5.6 修，0.5.5 未修）

**feature**：std::make_reverse_iterator · **paper**：LWG 2285 · **std**：C++14（[reverse.iter.make]）· **page**：iterator/make reverse iterator
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/make_reverse_iterator.html`；LWG2285 提供工厂函数 make_reverse_iterator，便于在算法中临时构造 reverse_iterator 而不必写完整类型。
- **用例**：`case.cpp`：指针数组 + vector + std::copy + 与 rbegin 等价 + base() + 类型检查（make_reverse_iterator 返回 reverse_iterator<Iter> 本身）。
- **三方实测**：`case.cpp` gcc=clang cc=0/run=0 md5 `290b945ee7725793fbcafce1de737013`；ftlc cc=0/run=0 md5 `30c2b5a0f1ba697667c1cb560375915a`，唯一差异字段 `tvr=0`（gcc/clang `tvr=1`）。
- **DIFF**：`make_reverse_iterator(v.end())` 的类型应与 `v.rbegin()` 同型；ftlc 返回 `std::reverse_iterator<int*>` 而 `v.rbegin()` 返回 `__ftl_rev<int>`（ftlc 内嵌库的私有类型），两者不同型 → static_assert 失败（min repro `min_make_rev_type.cpp`：gcc=clang cc=0，ftlc cc=1）。
- **查重**：GitHub `rysana-os/ftlc` 搜索「reverse_iterator」「make_reverse_iterator」→ **#32**（closed，0.4.22 报告，jrysana 2026-12-26 说 reverse_iterator 类型 by design；**2026-12-30 更新：0.5.6 已修**，rbegin()/rend() 返回 std::reverse_iterator<iterator>）。docs/differences.md:87 明确写了这一点。→ **known #32, no new issue**。
- **0.5.5 实测**：本批 ftlc 0.5.5 仍呈现（#32 的 `min_find_if_mix.cpp` 原样复现失败）；`/mnt/sda2/clangdev/ftlc/versions/056-stage1-ftlc`（0.5.6 stage1）实测 min repro cc=0（已修，仅记录）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
