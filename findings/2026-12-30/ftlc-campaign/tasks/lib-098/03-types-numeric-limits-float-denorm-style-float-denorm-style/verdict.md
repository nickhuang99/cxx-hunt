# 03-types-numeric-limits-float-denorm-style-float-denorm-style — float_denorm_style — 支持

**Feature**: float_denorm_style  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（numeric_limits / climits / type_traits / type_info / type_index）；本页属于 `types/numeric limits/float denorm style`（float_denorm_style）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=21a5cbff9a88
- clang cc=0 run=0 stdout md5=21a5cbff9a88
- ftlc  cc=0 run=0 stdout md5=21a5cbff9a88
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 21a5cbff9a88

详见 `case.cpp` / `cmd.txt` / `result.txt`。
