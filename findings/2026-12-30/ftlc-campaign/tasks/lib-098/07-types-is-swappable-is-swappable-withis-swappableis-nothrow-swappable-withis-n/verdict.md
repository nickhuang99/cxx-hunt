# 07-types-is-swappable-is-swappable-withis-swappableis-nothrow-swappable-withis-n — is_swappable_withis_swappableis_nothrow_swappable_withis_nothrow_swappable — DIFF

**Feature**: is_swappable_withis_swappableis_nothrow_swappable_withis_nothrow_swappable  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_same.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（numeric_limits / climits / type_traits / type_info / type_index）；本页属于 `types/is swappable`（is_swappable_withis_swappableis_nothrow_swappable_withis_nothrow_swappable）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_same.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=1 run=n/a stdout md5=-
- clang cc=1 run=n/a stdout md5=-
- ftlc  cc=0 run=0 stdout md5=84e6473e5c7d
- same_out=false

## DIFF
std::is_swappable/is_swappable_with/is_nothrow_swappable 是 C++17 @ c++11 → 版本门缺失（version-gate family #1365/#1371/#1373/#1413-1416）

## 判定
**Verdict: DIFF** — std::is_swappable/is_swappable_with/is_nothrow_swappable 是 C++17 @ c++11 → 版本门缺失（version-gate family #1365/#1371/#1373/#1413-1416）

详见 `case.cpp` / `cmd.txt` / `result.txt`。

## DIFF 材料
- `repro_min.cpp`：最小复现（std::is_swappable / is_swappable_with / is_nothrow_swappable(_with)）
- `probe_std.cpp`：同一 repro 在 -std=c++17 下三方对照（证明是版本门缺失，不是实体缺失）
- `dedup-search.txt`：GitHub 查重（version-gate family #1365/#1371/#1373/#1413-1416）
- `issue-draft.md`：NOT a new issue（归已知家族）
