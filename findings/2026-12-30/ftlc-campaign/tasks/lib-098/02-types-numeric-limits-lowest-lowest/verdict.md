# 02-types-numeric-limits-lowest-lowest — lowest — 支持

**Feature**: lowest  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（numeric_limits / climits / type_traits / type_info / type_index）；本页属于 `types/numeric limits/lowest`（lowest）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=41f9fa21fd5e
- clang cc=0 run=0 stdout md5=41f9fa21fd5e
- ftlc  cc=0 run=0 stdout md5=41f9fa21fd5e
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 41f9fa21fd5e

详见 `case.cpp` / `cmd.txt` / `result.txt`。
