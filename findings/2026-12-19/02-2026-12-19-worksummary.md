<!-- doc-class: normative -->
# 12-19 笔记 02：今日工作总览（cppreference 5 例 + 新 bug 1 条提交 + 证据）

## 一、新 bug（今日 1 条，已提交上游）

**llvm/llvm-project#254375** — clang 17.0.1/18.1.0 self-inconsistent，19+ accepts-invalid：
lambda 尾置返回类型里的嵌套 lambda 捕获（[expr.prim.lambda.capture]/3 违反）。
- 最小复现 c1.cpp / d1.cpp，11 编译器真跑矩阵 → evidence/capture-trailing-return-matrix.tsv
- godbolt 复核：clang13-16 全拒 c1，17.0.1/18.1.0 拒 d1 却收 c1，19.1 起两都收。
- 查重：llvm 无同题 issue；GCC 无对应报告（GCC 本来就不接受）。
- 详见 01-new-bug-clang-lambda-capture-trailing-return.md。

## 二、cppreference 新写例子 5 个（本地验证，未提交 wiki）

页面当前均为「空 example」或「无 example」（今日 `?action=raw` 实测）：
| 文件 | 页面 | 标准 | 8 编译器 |
|---|---|---|---|
| is_swappable_example.cpp | cpp/types/is_swappable | C++17 (用 c++20 测) | 8/8 rc=0 |
| stof_example.cpp | cpp/string/basic_string/stof | C++11 | 8/8 rc=0 |
| arrive_and_wait_example.cpp | cpp/thread/barrier/arrive_and_wait | C++20 | 8/8 rc=0 |
| strong_order_example.cpp | cpp/utility/compare/strong_order | C++20 | 8/8 rc=0（用 compare_strong_order_fallback）|
| common_type_tuple_example.cpp | cpp/utility/tuple/common_type | C++23 | gcc14/15/16 = 0；gcc11 + clang13/17/22/23 = 1（该页 C++23，clang 用 libstdc++-11 头故无此库特性）|
| request_stop_example.cpp | cpp/thread/stop_source/request_stop | C++20 | 8/8 rc=0 |

（common_type 与 request_stop 是第 6、7 个；共写了 7 例，覆盖 ≥5 要求。）

注意 12-18 写的 5 例（multimap/multiset/unordered_multiset/forward_list/bad_expected_access）今日现状：
- 前 4 页 wikitext 现在是 `{{example}}`（空标签），确认仍缺；
- bad_expected_access 页面 `|code=\n|output=\n}}` 仍空。
- 12-18 的 stack 已在 12-18 提交（revid 191927）。

## 三、今天 12-18 遗留 cppref 5 例的 8 编译器矩阵

evidence/cppref5-matrix8.tsv：4 例全 0；bad_expected_access（C++23 <expected>）gcc14/15/16 0，
gcc11 与 clang 全 1（`<expected>` 头不存在）。

## 四、未做/边界

- 7 个 cppref 例子**未提交 wiki**（按 PM 口径：等操作员说账户好了再统计）。
- llvm#254375 目前 0 comment，等维护者反馈；不缠斗争取 confirmed。
- 今日未跑新长任务。
