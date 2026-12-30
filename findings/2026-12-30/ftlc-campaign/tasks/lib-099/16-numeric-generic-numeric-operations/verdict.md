# 16-numeric-generic-numeric-operations — Generic numeric operations — 支持

**Feature**: Generic numeric operations  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/iota.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（byte / type_identity / type_info） + algorithm / numeric；本页属于 `numeric`（Generic numeric operations）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/iota.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=7e48444fc4ce
- clang cc=0 run=0 stdout md5=7e48444fc4ce
- ftlc  cc=0 run=0 stdout md5=7e48444fc4ce
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 7e48444fc4ce

详见 `case.cpp` / `cmd.txt` / `result.txt`。
