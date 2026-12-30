# HP 验收 · cpp17-lib-batch-06（task 01a2c583-efbc-732e-9c02-6d0d5b799518，commit cd793c5）

- 20 成员：19 支持 + 1 DIFF（as_const）
- HP 亲自复现 DIFF（-std=c++17 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）:
  - repro_deleted_unevaluated.cpp（void f(int) = delete; static_assert(sizeof(decltype(f(0))) == 1, ...)）→ **ftlc=0 gcc=1 clang=1**
  - repro_as_const_unevaluated.cpp（std::as_const(0)）→ **ftlc=0 gcc=1 clang=1**
  - 根因 = `Parser::static_assertion()` softly 吞错（known #410，open，现查 comments=0）→ **no new issue，不重提**
- 抽查 2 个支持用例（optional、variant）: ftlc=0 gcc=0 输出逐字节相同。
- 结论：worker 交付真实；0 新 issue。cxx-hunt 三端点同步。
