# 08-types-size-t-size-t — size_t — 支持

**Feature**: size_t  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/max_align_t.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（numeric_limits / climits / type_traits / type_info / type_index）；本页属于 `types/size t`（size_t）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/max_align_t.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=aaf0288bbddc
- clang cc=0 run=0 stdout md5=aaf0288bbddc
- ftlc  cc=0 run=0 stdout md5=aaf0288bbddc
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 aaf0288bbddc

详见 `case.cpp` / `cmd.txt` / `result.txt`。
