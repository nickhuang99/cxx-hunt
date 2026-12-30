# HP 验收 · cpp20-lib-batch-17（task 01a2c5e9-e9d7-78ce-b4cb-aa7e06062f27，C++20 utility 20 成员）

- 20 成员：12 支持 + 8 DIFF（3 根因：1 新 + 1 新 + 1 known）
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：9 个 repro 全部复现（5=0 6=0 gcc=1 clang=1）
  - 05-strong_ordering / 10-compare_three_way / 17-is_eq / 18-is_neq / 06-weak（int↔ordering、ordering→bool）→ 同一根因，合并 **#1405**（[cmp.categories] 转换，godbolt cjhhj3EdW）
  - 09-compare_three_way_result/repro_min → **#1406**（alias 形式接受占位类型，godbolt 7Gxrdx6hG）
  - 07-partial_ordering（partial->strong 隐式转换）→ 并入 #1405（与 #1295 家族同区域）
  - 20-intcmp → known **#1121** open，不重提
  - 06-weak 的 partial->weak → known #1295 open
- 查重（API 现查）：strong_ordering bool→0；is_eq int→0；compare_three_way_result→0；ordering int convert→2 无关
- 结论：worker 交付真实；2 条新 issue（#1405/#1406）。
