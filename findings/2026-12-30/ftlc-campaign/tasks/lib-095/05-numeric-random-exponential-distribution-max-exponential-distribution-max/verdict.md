# 05-numeric-random-exponential-distribution-max-exponential-distribution-max — exponential_distribution::max — 支持

**Feature**: exponential_distribution::max  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/exponential_distribution/operator_cmp.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
numeric/random（各引擎与分布 max）+ numeric/math + numeric/ratio + numeric/complex；本页属于 `numeric/random/exponential distribution/max`（exponential_distribution::max）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/exponential_distribution/operator_cmp.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=a1998c306f87
- clang cc=0 run=0 stdout md5=a1998c306f87
- ftlc  cc=0 run=0 stdout md5=a1998c306f87
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 a1998c306f87

详见 `case.cpp` / `cmd.txt` / `result.txt`。
