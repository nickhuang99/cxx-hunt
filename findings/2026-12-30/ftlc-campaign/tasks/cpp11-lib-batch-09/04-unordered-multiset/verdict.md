# 04-unordered-multiset — std::unordered_multiset — DIFF

**Feature**: std::unordered_multiset  **cppreference**: container/unordered_multiset  **Standard**: N3337 23.5.7
**flags**: `-std=c++11 -O0`

## 为什么引入（why）
允许重复键的哈希容器，count/equal_range/erase(key) 返回或删除全部重复项。

## 三方结果
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 a7120e36b500（count/equal_range/erase(key)/insert/erase(pos)） |
| probe_extract.cpp | 1 | 1 | 0 | gcc/clang: no member `extract`；ftlc cc=0 run=0 |
| probe_merge.cpp | 1 | 1 | 0 | gcc/clang: no member `merge`；ftlc cc=0 run=0 |
| min_repro.cpp | 1 | 1 | 0 | 同 probe_extract |

## 判定
**Verdict: DIFF** — C++17 `extract()`/`merge()`（P0083R3）在 `-std=c++11` 下 ftlc 可见并运行 → 版本门缺失（与已开 #1414/#1415 同根因，但 flag 为 c++11，查重无重复）。
证据：`min_repro.cpp`、`probe_extract.cpp`、`probe_merge.cpp`、`dedup-search.txt`、`issue-draft.md`。
