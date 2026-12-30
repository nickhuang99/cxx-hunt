# 13-set-emplace — set::emplace — DIFF

**Feature**: set::emplace  **cppreference**: container/set/emplace  **Standard**: N3337 23.2.4
**flags**: `-std=c++11 -O0`

## 为什么引入（why）
C++11 变参原地构造元素，避免临时对象拷贝/移动；返回 pair<iterator,bool>。

## 三方结果
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 3448614373fc（pair 构造/重复键/string 变参/有序输出） |
| neg1.cpp / min_repro.cpp: `set<int>::emplace("text")` | 1 | 1 | 0 | gcc: `invalid conversion from 'const char*' to 'int'`；clang: `cannot initialize a new value of type 'int'`；ftlc cc=0 run=0 并插入垃圾值（`size=1`，程序里读到 4213360） |

## 判定
**Verdict: DIFF** — `emplace` 未约束实参可转换为 value_type：非法实参三方应拒，ftlc 接受并存入未初始化数据（不只是缺诊断，是运行期数据损坏）。
证据：`min_repro.cpp`、`neg1.cpp`、`dedup-search.txt`、`issue-draft.md`。
