# 03-unordered-set — std::unordered_set — DIFF

**Feature**: std::unordered_set  **cppreference**: container/unordered_set  **Standard**: N3337 23.5.6
**flags**: `-std=c++11 -O0`

## 为什么引入（why）
无重复键的无序哈希容器，平均 O(1) 查找/插入，不依赖比较序。

## 三方结果（gcc 16.2.0 / clang 23.1.7+gcc16 头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 0b0a5aaf00b9（insert/emplace/count/find/erase/rehash/reserve/clear） |
| neg1.cpp（hash 可调用但返回常量） | 0 | 0 | 0 | same md5 965fa4e4e756 — 合法，仅弱哈希 |
| probe_contains.cpp | 1 | 1 | 0 | gcc/clang: no member `contains`；ftlc 编译通过并运行（rc=1，程序语义） |
| min_repro.cpp | 1 | 1 | 0 | 同上，C++20 `contains()` 在 -std=c++11 可见 |

## 判定
**Verdict: DIFF** — 正例三方一致；C++20 `contains()`（P0458R2）在 `-std=c++11` 下 gcc/clang 拒而 ftlc 接受并运行 → 版本门缺失，与 #1371/#1373/#1413/#1414/#1415 同族（新 flag c++11 下无重复 issue）。
证据：`min_repro.cpp`、`probe_contains.cpp`、`dedup-search.txt`、`issue-draft.md`。
