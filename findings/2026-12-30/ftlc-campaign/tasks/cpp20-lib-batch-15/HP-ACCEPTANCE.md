# HP 验收 · cpp20-lib-batch-15（task 01a2c5e9-cdc0-7297-9952-d106e638da16，C++20 iterator 剩余 20 成员）

- 20 成员：17 支持 + 3 DIFF（1 根因）
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - 01-indirect_binary_predicate/repro_min：ftlc 输出 `ibp=1 ier=1 isw=1` vs gcc `0 0 0`（rows 01/02/03 同根因）→ **#1407**（godbolt q3bqo69K8）
- 查重（API 现查）：indirect_binary_predicate → 0
- 结论：worker 交付真实；1 条新 issue（#1407）。
