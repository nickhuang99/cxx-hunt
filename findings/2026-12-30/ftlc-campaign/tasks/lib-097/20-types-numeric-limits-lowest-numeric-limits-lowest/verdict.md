# 20-types-numeric-limits-lowest-numeric-limits-lowest — numeric_limits::lowest — 支持

**Feature**: numeric_limits::lowest  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility/bitset test、exit/atexit、memory（allocator / auto_ptr / owner_equal / allocation_result / GC / new）+ locale + numeric_limits；本页属于 `types/numeric limits/lowest`（numeric_limits::lowest）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/numeric_limits.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=13d4a8b30ba2
- clang cc=0 run=0 stdout md5=13d4a8b30ba2
- ftlc  cc=0 run=0 stdout md5=13d4a8b30ba2
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 13d4a8b30ba2

详见 `case.cpp` / `cmd.txt` / `result.txt`。
