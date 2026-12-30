# 08-threeway-comparison-category — 判定: DIFF

**Feature 论文**: P1186R3

**引入动机与本地文档**: cppreference language/default_comparisons.html「Synthesizing three-way comparison」+ compiler_support/20.html；ISO [class.spaceship] / [over.match.oper]。引入动机：defaulted `<=>` 可以显式声明返回类别（strong/weak/partial），并让 `<=>` 的结果按该类别合成；关系运算符 `a>b` 等的重写候选只来自 `<=>`。

正例 case.cpp（defaulted `<=>` 返回 strong_ordering/weak_ordering/partial_ordering 三类别）：三方 cc=0、run_rc=0、stdout `1 0 1 1 1 1` md5 `71df3a51fc33d6b1623f87a88fea0011`。
**反例 DIFF**：neg_synthesized_gt_from_lt.cpp / repro_min.cpp —— 只定义 `operator<` 的类写 `a > b`（且 `a >= b` / `a <= b`）。gcc 16.2.0 与 clang 23.1.7 均 cc=1（gcc: `no match for 'operator>'`；clang: `invalid operands to binary expression`），ftlc 0.5.5 **cc=0**，并把 `a>b` 算成 `b<a`（运行输出 `1 1 0`，sem：a=2,b=1 时 `a>b`=1 正确、`a>=b`=1 正确、`a<=b`=0 —— 于是错在「本应无法编译」）。C++20 [over.match.oper]/3.4.2：关系运算符的 rewritten candidate 只由 `operator<=>` 合成（参数反转），从不由 `operator<` 生成 `>`。同时 `a == b` 没有 `operator==` 时三方都正确拒绝（说明不是整体比较操作都松）。ftlc 在 -std=c++11/17/20 下都接受 —— 是解析期的运算符重写缺陷。查重：GitHub search 与 1274 条 issue 快照均无同题，见 dedup-search.txt。

**判定：DIFF**（gcc=clang 拒绝 `a > b`，ftlc 接受并运行；候选 bug，见 issue-draft.md）。
