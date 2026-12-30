# 13-default-comparisons-by-value — 判定: DIFF

**Feature 论文**: P1946R0

**引入动机与本地文档**: cppreference language/default_comparisons.html「Defaulted equality comparison operator」；ISO [class.compare.default]/1.3「either has two parameters of type const C& or two parameters of type C」（P1946R0）。引入动机：允许 defaulted 比较运算符的形参按值传递。

正例 case.cpp（`friend bool operator==(D, D) = default;` 友元按值、以及按值用户定义 `bool operator==(S other) const`）：三方 cc=0、run_rc=0、stdout `1 0` md5 `fa1c53cfad89089136b377113339ff82`。
**反例 DIFF**：neg_defaulted_member_by_value.cpp / repro_min.cpp —— 成员 defaulted `bool operator==(S) const = default;`（隐式对象参数是 `const S&`，显式形参是 `S`，两者类型不一致 [class.compare.default]/1.3 要求「都是 const C&」或「都是 C」）。gcc 16.2.0 cc=1（`defaulted member 'bool S::operator==(S) const' must have parameter type 'const S&'`），clang 23.1.7 cc=1（`invalid parameter type for defaulted equality comparison operator; found 'S', expected 'const S &'`），ftlc 0.5.5 **cc=0** 并运行出 `1`。旁证：`bool operator==(S) = default;`（非 const 成员，gcc/clang 也拒）ftlc 同样接受；而 `bool operator==(const S&) const = default;` 三方正确接受 —— 说明 ftlc 对 defaulted 等比较的形参类型检查整体缺失。查重：GitHub 与 1274 条快照无同题（见 dedup-search.txt）。

**判定：DIFF**（gcc=clang 拒绝 defaulted 成员比较按值形参，ftlc 接受；候选 bug，见 issue-draft.md）。
