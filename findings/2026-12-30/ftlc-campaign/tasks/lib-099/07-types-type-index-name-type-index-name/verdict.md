# 07-types-type-index-name-type-index-name — type_index::name — 支持

**Feature**: type_index::name  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type_index/hash.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（byte / type_identity / type_info） + algorithm / numeric；本页属于 `types/type index/name`（type_index::name）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type_index/hash.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=cb9d737dbf6f
- clang cc=0 run=0 stdout md5=cb9d737dbf6f
- ftlc  cc=0 run=0 stdout md5=cb9d737dbf6f
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 cb9d737dbf6f

详见 `case.cpp` / `cmd.txt` / `result.txt`。
