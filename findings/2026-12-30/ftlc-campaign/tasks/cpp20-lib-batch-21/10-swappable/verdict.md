# 10-swappable — std::swappable / std::swappable_with — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::swappable / std::swappable_with`（C++20，P0898R3 Concepts library）
- **page**：cppreference `cpp/concepts/swappable`；规范：ISO C++20 [concept.swappable]（/mnt/sda3/diabloforum/cxx-2026-12-02/concept.swappable.html；cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/concepts/swappable.html）
- **为什么引入**：统一 ranges::swap 约束（ADL swap / 数组逐元素 / move_constructible+assignable_from 静默交换）。
- **用例**（`case.cpp`）：std::swappable / std::swappable_with 的约束模板典型用法 + 全类型矩阵逐条打印 concept/type-trait 布尔位（含 cv/ref/数组/函数/void/自定义类型的边界与反例，矩阵内嵌）；`neg.cpp` 独立最小反例，三方均须拒绝（已实测三方 cc=1）。
- **实测**：case.cpp 三方 cc=0 run=0，但输出不同：gcc/clang md5 6752e99f8c49219626f8a37b2f8a10a2（`use=2,1,4,3,6,5|sw=11101110|with=100110|td=000|adl=1|no=1`），ftlc md5 5d14c266876c05aa2eba419008697595（`use=2,1,4,3,6,5|sw=11101110|with=100110|td=111|adl=1|no=1`）。
- **依据/备注**：**DIFF 依据**：ISO C++20 [concept.swappable] (P0898R3)。swappable<T> 经 ranges::swap 的 expression-equivalent 规则 (2.3) 要求 T 为左值同类型且 **move_constructible<T> && assignable_from<T&, T>**；而 move_constructible<T> = constructible_from<T,T> && convertible_to<T,T>，constructible_from 依赖 **destructible<T> = is_nothrow_destructible_v<T>**（[concept.destructible]）。潜在抛出析构的类型 destructible<T>=false → move_constructible<T>=false → 只有 deleted 的 ADL swap → swappable<T>=false（GCC/Clang 实测 0）。ftlc 的 `__ftl_swappable_v`（src/rt/prelude/type_traits.hpp:594-597）用 `is_move_constructible_v<T> && is_move_assignable_v<T>` 短路，未检查 nothrow 析构 → 报 1（错误接受）。 最小复现 `repro_min.cpp`：gcc/clang `swappable<TD>=0, swappable_with<TD&,TD&>=0, swappable<TD[2]>=0`，ftlc `td=111（三个均为 1）`（实测，见 result/issue-draft）。查重关键词 ['swappable', 'destructible', 'noexcept', 'move_constructible', '__ftl_swappable_v', 'concept', 'range.swap']；本地 /tmp/ftlcstats/issues.json（1274 条，#1..#1500 区间）过滤："swappable" 7 条——#822(closed,flat_map::swap noexcept)、#980/#982/#983(swap 调用/ADL)、#1051、#1095、#1125，无一涉及 swappable concept 对 potentially-throwing 析构型的判定；"noexcept.*destructor|destructible.*noexcept" 0 条。→ 新 issue 候选 → 新 issue 候选，见 `issue-draft.md`、`dedup-search.txt`。
- **FTM**：`__cpp_concepts` ftlc 201907L vs gcc/clang 202002L（属 #701 已知 FTM 宏族，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
