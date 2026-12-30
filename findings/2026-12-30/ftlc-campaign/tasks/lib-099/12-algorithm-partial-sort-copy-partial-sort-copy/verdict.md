# 12-algorithm-partial-sort-copy-partial-sort-copy — partial_sort_copy — 支持

**Feature**: partial_sort_copy  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/is_sorted.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（byte / type_identity / type_info） + algorithm / numeric；本页属于 `algorithm/partial sort copy`（partial_sort_copy）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/is_sorted.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=6725baad7dd9
- clang cc=0 run=0 stdout md5=6725baad7dd9
- ftlc  cc=0 run=0 stdout md5=6725baad7dd9
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 6725baad7dd9

详见 `case.cpp` / `cmd.txt` / `result.txt`。
