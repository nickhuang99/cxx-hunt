# 11-utility-bitset-to-ullong-to-ullong — to_ullong — 支持

**Feature**: to_ullong  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/bitset.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility（pair / bitset / function / placeholders / va_arg）+ types/is_within_lifetime；本页属于 `utility/bitset/to ullong`（to_ullong）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/bitset.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=0 run=0 stdout md5=80f5b8653b63
- clang cc=0 run=0 stdout md5=80f5b8653b63
- ftlc  cc=0 run=0 stdout md5=80f5b8653b63
- same_out=true


## 判定
**Verdict: 支持** — gcc=clang=ftlc cc=0 run=0 stdout 一致 md5 80f5b8653b63

详见 `case.cpp` / `cmd.txt` / `result.txt`。
