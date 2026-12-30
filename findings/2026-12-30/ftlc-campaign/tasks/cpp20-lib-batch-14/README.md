# cpp20-lib-batch-14 — C++20 container 成员（20 条 since-cxx20 成员表）

- 清单：`cpp20-lib-batch-14.features.txt`（20 条，逐行 feature<TAB>page<TAB>std），brief：`cpp20-lib-batch-14.brief.md`
- 三方口径：`-std=c++20 -O0`；ftlc 0.5.5（`FTLC_NOCACHE=1`）/ gcc 16.2.0 / clang 23.1.7（GCC16 libstdc++ 头 + `-lstdc++ -latomic`）
- 汇总：`batch-result.tsv`（20 行 × 9 列，无表头）；每 feature 目录含 `case.cpp` / `cmd.txt` / `result.txt` / `verdict.md`（+ `n01neg.cpp` 反例；DIFF 另有 `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md`）
- 重跑：`bash run_all.sh <sandbox-dir>`（沙盒用 `mktemp -d /tmp/ftlc-b14-XXXXXX`）

## 结论分布：18 支持 / 0 拒绝 / 0 ftlc-unsupported / 2 DIFF

| # | feature | verdict | 要点 |
|---|---|---|---|
| 01 | set::contains | 支持 | 正例 const/非 const/空 set/less<> 异构查找三方一致；string_view 反例三方同拒 |
| 02 | operator== / <=> (std::set) | 支持 | strong_ordering；空 set；NoCmp 反例三方同拒 |
| 03 | erase_if(std::set) | 支持 | 返回 size_type；全假/全真谓词；std::erase(set) 反例三方同拒 |
| 04 | contains const/transparent | 支持 | 透明比较器 const char* 异构；非透明反例三方同拒 |
| 05 | set relational | 支持 | 6 运算符三组三方一致；跨比较器类型反例三方同拒 |
| 06 | multiset::contains | 支持 | 重复键/空/const；string_view 反例三方同拒 |
| 07 | erase_if(std::multiset) | 支持 | 重复值全删；返回 size_type；std::erase 反例同拒 |
| 08 | multiset operator== / <=> | 支持 | 多重集计数敏感相等；strong_ordering |
| 09 | multiset contains const/transparent | 支持 | 同 04；非透明反例同拒 |
| 10 | multiset relational | 支持 | 三方一致；跨比较器反例同拒 |
| 11 | array operator== / <=> | 支持 | N==0 / weak(仅<) / strong；NoCmp 反例同拒 |
| 12 | std::to_array | **DIFF** | 正例（copy/move/constexpr/remove_cv）三方一致；`to_array(unique_ptr lvalue)` gcc/clang 拒（Mandates）ftlc 收并运行 double-free → 新候选 |
| 13 | array relational | 支持 | 三方一致；跨元素类型反例同拒 |
| 14 | vector operator== / <=> | 支持 | 含 constexpr vector 比较；EqOnly 反例同拒 |
| 15 | vector erase / erase_if | 支持 | vector<bool>、空容器、未命中；两参谓词反例同拒 |
| 16 | vector relational | 支持 | 三方一致；无 operator== 元素反例同拒 |
| 17 | queue relational | 支持 | 三方一致；无 operator== 元素反例同拒 |
| 18 | queue operator<=> | **DIFF** | 正例 queue<int> strong_ordering 三方一致；`queue<int, MyCont>`（非 three_way_comparable）ftlc 接受、gcc/clang 拒 → 新候选（ftlc 无 queue::operator<=>，走 < 回退） |
| 19 | list operator== / <=> | 支持 | 三方一致；无 operator== 元素反例同拒 |
| 20 | list erase / erase_if | 支持 | 三方一致；两参谓词反例同拒 |

## FTM
三方 `-std=c++20 -dM -E` 实测 `__cpp_lib_to_array=201907L` / `__cpp_lib_erase_if=202002L` / `__cpp_lib_three_way_comparison=201907L` 一致，无 #701 类差异。

## DIFF 新候选（HP 复核后再提）
1. **12-to-array**：`src/rt/prelude/array_optional.hpp:636` `to_array(T(&)[N])` 缺 [array.creation]/1 Mandates 检查（`is_constructible_v<remove_cv_t<T>, T&>`）；多维数组 `to_array(int[2][3])` 同根因（n01neg）。
2. **18-queue-spaceship**：`src/rt/prelude/adaptors.hpp` `class queue` 无 `operator<=>`；`queue<T, Container>` 在 Container 非 `three_way_comparable` 时 `a<=>b` 仍被接受（[queue.ops]/7 约束未强制）。
