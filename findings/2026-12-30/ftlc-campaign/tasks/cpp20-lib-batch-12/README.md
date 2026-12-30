# cpp20-lib-batch-12 — C++20 ranges CPO 家族（20 条 since-cxx20 成员）

- 三方口径：`-std=c++20 -O0`；ftlc 0.5.5（`FTLC_NOCACHE=1`）/ gcc 16.2.0 / clang 23.1.7（GCC16 libstdc++ 头）
- 清单：`tasks/cpp20-lib-batch-12.features.txt`（20 条）
- 汇总：`batch-result.tsv`（20 行 × 9 列，无表头）；每 feature 目录含 `case.cpp` / `cmd.txt` / `result.txt` / `verdict.md`（+ `n01neg.cpp` 反例，DIFF 另有 `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md`）
- FTMC：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`、`__cpp_lib_string_view` 201606L vs 201803L → known #701，不重报

## 结论分布：14 支持 / 0 拒绝 / 0 ftlc-unsupported / 6 DIFF

| # | feature | verdict | 要点 |
|---|---|---|---|
| 01 | ranges::begin | 支持 | 正例三方 cc=0 同输出；rvalue vector 反例三方同拒 |
| 02 | ranges::end | 支持 | 数组/vector/带 sentinel 的 ADL range 三方一致 |
| 03 | ranges::cbegin | **DIFF** | 正例三方一致；`MutOnly`（begin 非 const）该被拒 cbegin/cend/crbegin/cdata 均 ftlc 接受 → 新候选 |
| 04 | ranges::cend | **DIFF** | 同 03 根因 |
| 05 | ranges::rbegin | 支持 | forward_list 反例三方同拒 |
| 06 | ranges::rend | **DIFF** | `rend(array)` 先于 `rbegin(array)` 出现 → ftlc cc=1，gcc/clang cc=0；换序即过 → 解析顺序 bug |
| 07 | ranges::crbegin | **DIFF** | 同 03 根因 |
| 08 | ranges::crend | **DIFF** | `crend(array)` 先于 `crbegin(array)` → ftlc cc=1（同 06 根因） |
| 09 | ranges::size | 支持 | array/vector/ADL size/sized sentinel 三方一致；unknown bound 反例三方同拒 |
| 10 | ranges::ssize | 支持 | 有符号类型 + ptrdiff_t 宽度三方一致 |
| 11 | ranges::empty | 支持 | member empty / size==0 / begin==end 三路一致 |
| 12 | ranges::data | 支持 | 数组/vector/member data/连续 range；rvalue vector 反例三方同拒 |
| 13 | ranges::cdata | **DIFF** | 正例三方一致；non-const-only range ftlc 接受（同 03 根因） |
| 14 | range_size_t / range_difference_t / range_value_t | 支持 | 别名三方一致；非 range substitution 三方同 |
| 15 | ranges::dangling | 支持 | trivially default constructible / 变参构造 / borrowed_iterator_t 映射 |
| 16 | borrowed_iterator_t / borrowed_subrange_t | 支持 | lvalue→iterator、rvalue→dangling、string_view/span/subrange 三方一致 |
| 17 | ranges::range | 支持 | member/ADL/array/vector/non-range/BadBegin 一致 |
| 18 | ranges::borrowed_range | 支持 | string_view/array/span/lvalue、用户 enable_borrowed_range 特化一致 |
| 19 | ranges::sized_range | 支持 | size()/disable_sized_range 特化/sized sentinel 一致 |
| 20 | ranges::view | 支持 | string_view/ref_view/enable_view 特化/view_base/非 movable 一致 |

**DIFF 根因（两条）**：
1. 顺序依赖（06 / 08）：ftlc 的 `__ranges_rbegin` 在 `rend`/`crend` 先被用于数组时被过早特化/重载集被污染，随后显式 `ranges::rbegin`/`crbegin` 报 `no matching function for call to '__ranges_rbegin(...)'`。换序、换成类类型、单独 rend 均正常。见 `06-ranges-rend/issue-draft.md`、`08-ranges-crend/issue-draft.md`。
2. const-cast 未强制（03/04/07/13）：ftlc `src/rt/prelude/ranges.hpp:4322` 的 `__ftl_pconst` 在 `const R` 不是 range 时回退为非 const range，使 cbegin/cend/crbegin/cdata 接受 non-const-only 的 range（gcc/clang 拒）。见 `03-ranges-cbegin/issue-draft.md`、`13-ranges-cdata/issue-draft.md`。

查重：GitHub rysana-os/ftlc 17 组查询均无匹配（见各 DIFF 目录 `dedup-search.txt`）。
