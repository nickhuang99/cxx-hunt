# HP 验收 · cpp20-lib-batch-09（task 01a2c5c6-8606-74b2-b2de-7ebda59252dc，C++20 iterator 20 成员）

- 20 成员：19 支持 + 1 DIFF
- HP 亲测 06-sentinel_for/repro_min.cpp（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - ftlc `vi_is_intptr=1 snt_vi=1` vs gcc/clang `vi_is_intptr=0 snt_vi=0` → 真 DIFF → 新 issue **#1385**（vector/string 迭代器就是裸指针，sentinel_for 误判，godbolt d94aGzezT）
- 查重（API 现查）：vector iterator raw pointer→1(#701)；__normal_iterator→0；sentinel_for→3(#1127/#1097/#1129 无关)；相关 open #650（span::const_iterator）
- 今日累计 issue 口径 133（API author=nickhuang99 created:2026-12-30，见 ../../NUMBERING.md）
- 结论：worker 交付真实；1 条新 issue（#1385）。
