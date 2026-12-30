# 11-ctad-aggregates — 判定: 支持

**Feature 论文**: P1816R0P2082R1

**引入动机与本地文档**: cppreference language/class_template_argument_deduction.html「Aggregate deduction」+ compiler_support/20.html；ISO [over.match.class.deduct]（P1816R0 聚合 CTAD、P2082R1 聚合 CTAD 支持带默认实参/嵌套）。引入动机：`Pair p{1, 2.5}` 直接从花括号初始化推出聚合模板参数。

case.cpp：`Pair p{1, 2.5}`、`Wrap w{42}`、`Arr a{{1,2,3}}`、`std::array ar = {1,2,3,4}` —— 三方 cc=0、run_rc=0、stdout `1 2.5 42 3 3|4 4|` md5 `f0bd0db350d961a9172f8bb96c5b399c`。
负例：neg_aggregate_narrowing.cpp（`P<int,int> p{1, 2.5}` 花括号收窄）三方 cc=1；neg_too_many_init.cpp（`W w{1, 2}` 成员数过多）三方 cc=1。

**判定：支持**（正例/负例三方一致）。
