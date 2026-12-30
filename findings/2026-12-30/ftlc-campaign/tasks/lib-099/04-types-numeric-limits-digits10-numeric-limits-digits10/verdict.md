# 04-types-numeric-limits-digits10-numeric-limits-digits10 — numeric_limits::digits10 — 支持

**Feature**: numeric_limits::digits10  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits/max_digits10.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（byte / type_identity / type_info） + algorithm / numeric；本页属于 `types/numeric limits/digits10`（numeric_limits::digits10）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits/max_digits10.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=8e1cc8a7c5ba
- clang cc=0 run=0 stdout md5=8e1cc8a7c5ba
- ftlc  cc=0 run=0 stdout md5=8e1cc8a7c5ba
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 8e1cc8a7c5ba

详见 `case.cpp` / `cmd.txt` / `result.txt`。
