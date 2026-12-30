# HP 验收 · cpp20-lib-batch-10（task 01a2c5c6-8d5a-7cc4-9212-836f7fa6817b，C++20 algorithm 20 成员）

- 20 成员：17 支持 + 3 DIFF
- HP 亲测（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 02-shift/repro_min.cpp（ranges::shift_left 是 C++23）ftlc=0 gcc=1 clang=1；repro_min_const.cpp（const 元素 shift_left）ftlc=0 gcc=1 clang=1 → 合并 **#1391**（godbolt 8EKoansMf / 1jEe8sdse）
  - 03-lex_compare_three_way/repro_min.cpp（bool 比较器）ftlc=0 gcc=1 clang=1 → **#1392**（[alg.three.way]/2 Mandates，godbolt e1Pe7M3f5）
  - 04-ranges-for_each/repro_min.cpp：ftlc 输出 `1 1` vs gcc/clang `0 0`（move-only callable 被接受）→ 现查 #1097 open → known 不重提
- 查重（API 现查）：shift_left C++20=0 / shift_left const=0 / lexicographical_compare_three_way=0
- 今日累计口径 API：见 ../../NUMBERING.md
- 结论：worker 交付真实；2 条新 issue（#1391/#1392）。
