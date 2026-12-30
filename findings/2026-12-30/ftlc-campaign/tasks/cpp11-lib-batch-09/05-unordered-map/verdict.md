# 05-unordered-map — std::unordered_map — DIFF

**Feature**: std::unordered_map  **cppreference**: container/unordered_map  **Standard**: N3337 23.5.4
**flags**: `-std=c++11 -O0`

## 为什么引入（why）
无序键值容器，operator[]/at/insert/emplace/find/erase 平均 O(1)。

## 三方结果
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 e603e82d04db（operator[]/insert/emplace/at/duplicate insert/erase loop/reserve） |
| probe_try_emplace.cpp | 1 | 1 | 0 | gcc/clang: no member `try_emplace`；ftlc cc=0 run=1 |
| min_repro.cpp | 1 | 1 | 0 | 同上 |

## 判定
**Verdict: DIFF** — C++17 `try_emplace()` 在 `-std=c++11` 下 ftlc 接受并运行 → 版本门缺失。
证据：`min_repro.cpp`、`probe_try_emplace.cpp`、`dedup-search.txt`、`issue-draft.md`。
