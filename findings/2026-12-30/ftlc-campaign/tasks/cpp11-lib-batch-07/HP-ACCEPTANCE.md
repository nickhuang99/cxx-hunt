# HP 验收 · cpp11-lib-batch-07（task 01a2c61a-bc3a-7d53-b36f-33bc2bc6f624，C++11 numeric random 20 成员）

- 20 成员：11 支持 + 9 DIFF（1 根因）
- HP 亲测（-std=c++11 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - normal-distribution/min_repro.cpp：`S<int>::T2 x(S<int>::T2(3));` ftlc=1 gcc=0 clang=0（0.5.5 与 0.5.6 同，`error: expected ')' but found '('`）；probe_param_type.cpp（std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5,2.5))）同 → 9 个分布同根因合并 **#1485**（godbolt zW35bh4cr）
  - 与 open #1186（`expected ')' but found '::'`）、closed #688 相邻但构造不同，正文已交叉引用
- 查重（API 现查）：qualified template-id functional cast→1(#72 无关)；param_type→0；"expected ')' but found '('"→52 相邻
- 结论：worker 交付真实；1 条新 issue（#1485）。
