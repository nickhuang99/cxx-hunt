# 17-utility-functional-function-uses-allocator-std-uses-allocator — std::uses_allocator — 支持

**Feature**: std::uses_allocator  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility（pair / bitset / function / placeholders / va_arg）+ types/is_within_lifetime；本页属于 `utility/functional/function/uses allocator`（std::uses_allocator）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=9fb062678068
- clang cc=0 run=0 stdout md5=9fb062678068
- ftlc  cc=0 run=0 stdout md5=9fb062678068
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 9fb062678068

详见 `case.cpp` / `cmd.txt` / `result.txt`。
