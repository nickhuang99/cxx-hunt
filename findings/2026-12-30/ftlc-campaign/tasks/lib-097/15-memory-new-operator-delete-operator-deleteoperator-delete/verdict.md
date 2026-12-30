# 15-memory-new-operator-delete-operator-deleteoperator-delete — operator deleteoperator delete[] — 支持

**Feature**: operator deleteoperator delete[]  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/get_new_handler.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility/bitset test、exit/atexit、memory（allocator / auto_ptr / owner_equal / allocation_result / GC / new）+ locale + numeric_limits；本页属于 `memory/new/operator delete`（operator deleteoperator delete[]）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/get_new_handler.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=7139ae34001f
- clang cc=0 run=0 stdout md5=7139ae34001f
- ftlc  cc=0 run=0 stdout md5=7139ae34001f
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 7139ae34001f

详见 `case.cpp` / `cmd.txt` / `result.txt`。
