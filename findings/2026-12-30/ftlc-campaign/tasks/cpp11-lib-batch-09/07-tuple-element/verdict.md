# 07-tuple-element — std::tuple_element — DIFF

**Feature**: std::tuple_element  **cppreference**: utility/tuple/tuple_element + container/array/tuple_element  **Standard**: N3337 20.4.2.5 / array.tuple
**flags**: `-std=c++11 -O0`

## 为什么引入（why）
编译期索引取 tuple/array/pair 第 N 个元素类型，泛型 tuple 代码与结构化拆解的类型桥梁。

## 三方结果
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 f1f5237c42d2（7 个 static_assert: tuple/array/pair/const） |
| neg1.cpp（tuple_element<5,tuple<int>>） | 1 | 1 | 1 | 三方均拒 — 正确 |
| neg2_array_oob.cpp / min_repro.cpp（tuple_element<3, array<int,2>>） | 1 | 1 | 0 | gcc/clang: `static assertion failed: array index is in range`；ftlc cc=0 run=0，且该 type 实为 `int`（越界索引被静默接受） |

## 判定
**Verdict: DIFF** — 越界 `std::tuple_element<I, std::array<T,N>>` 必须 ill-formed（[array.tuple] 只在 I<N 有效；cppreference "I must be in range"），ftlc 接受并给出类型。同类 pair 越界 ftlc 正确拒绝（cc=1）→ 缺口特定于 array 特化。
证据：`min_repro.cpp`、`neg2_array_oob.cpp`、`dedup-search.txt`、`issue-draft.md`。
