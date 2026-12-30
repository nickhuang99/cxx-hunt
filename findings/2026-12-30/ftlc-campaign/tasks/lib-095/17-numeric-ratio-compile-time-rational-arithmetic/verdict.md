# 17-numeric-ratio-compile-time-rational-arithmetic — Compile time rational arithmetic — 支持

**Feature**: Compile time rational arithmetic  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/ratio/ratio.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
numeric/random（各引擎与分布 max）+ numeric/math + numeric/ratio + numeric/complex；本页属于 `numeric/ratio`（Compile time rational arithmetic）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/ratio/ratio.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=da775f3fb5f4
- clang cc=0 run=0 stdout md5=da775f3fb5f4
- ftlc  cc=0 run=0 stdout md5=da775f3fb5f4
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 da775f3fb5f4

详见 `case.cpp` / `cmd.txt` / `result.txt`。
