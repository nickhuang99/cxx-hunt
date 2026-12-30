# 01-basic-string-view-ctor — DIFF

**Feature**: basic_string_view (constructor) — N3921 / P0220R1
**Why introduced**: N3921/P0220R1(C++17) 引入非拥有字符视图 std::basic_string_view；C++17 范围内可用的是 (1) 默认、(2) 拷贝、(3) (const CharT*, size_type)、(4) (const CharT*)。(5) `template<class It, class End>` 是 **since C++20**，(6) `template<class R> explicit` 是 **since C++23**，(7) `nullptr_t` deleted 是 since C++23——在 `-std=c++17` 下都不应参与重载。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html — 构造列表 (1)-(4) "(since C++17)"，(5) `template<class It, class End>` "(since C++20)"（P1391R4 范围构造），(6) `template<class R> explicit` "(since C++23)"（P1989R2），(7) nullptr_t deleted "(since C++23)"；(3) 注明 "s can contain null characters"。

## 穿透性用例
- `case.cpp` = `repro_min.cpp`: `std::string_view v(a, a + 4)`（const char* 对）——cppreference 构造 (5)，since C++20
- `leak_range.cpp`: `std::string_view v(r)`（range 类型）——cppreference 构造 (6)，since C++23
- `probe_positive.cpp`: (1)-(4) 合法构造 + 内嵌 NUL + nullptr+0 边界 + 布局断言（正对照）

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc | clang_cc | ftlc_cc | run | same_out |
|---|---|---|---|---|---|
| case.cpp (It/End) | 1 | 1 | **0** | ftlc run=4（size 4） | false — DIFF |
| leak_range.cpp (range) | 1 | 1 | **0** | ftlc run=5 | false — DIFF |
| probe_positive.cpp | 0 | 0 | 0 | 0/0/0 | true md5 `453e49ebd5f8cb12b2cb112644d55f47` |

模式扫描：ftlc 对两个泄漏构造在 `-std=c++11/14/17/20/23` 全部 rc=0；gcc/clang 的 (5) 只在 c++20+ 接受、(6) 只在 c++23 接受。

**Verdict: DIFF** — `-std=c++17` 下 gcc 16.2.0 / clang 23.1.7 拒绝的 C++20/C++23 构造 (5)(6)，ftlc 0.5.5 接受（版本门缺失）。ftlc 侧错误输出为空、`ftlc_run=4` 证明它真把调用编译成了运行时结果。C++17 合法构造 (1)-(4) 行为三方一致（正对照）。

相关：`__cpp_lib_string_view` ftlc=201606L vs gcc/clang=201803L、`__cpp_lib_string_udls` 未定义 → known #701（FTM 宏），不作为本 DIFF 的一部分。

## 根因（源码快照 04df8fc49ed8）
`src/rt/prelude/array_optional.hpp:204-216` 的 `class string_view` 把 (5) `template <class It, class End> requires __ftl_sv_iter<It, End, char>`（205 行）与 (6) `template <class R> requires __ftl_sv_from_range<...>`（207 行）无条件声明，没有 `#if __cplusplus >= 202002L` / `>= 202302L` 之类的标准版本门；ftlc 前端对 `-std=` 的库可见性也未裁剪这两个模板。见 GitHub 查重 `04`-style：`1233`（pair-from-tuple C++23 构造泄漏进 C++17）、`1329`（constexpr complex 泄漏）为同类但不同 feature → 候选 NEW（见 issue-draft.md + dedup-search.txt）。
