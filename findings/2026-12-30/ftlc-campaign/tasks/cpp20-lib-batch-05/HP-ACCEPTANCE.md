# HP 验收 · cpp20-lib-batch-05（task 01a2c5a4-c7be-7d32-84fc-e35a677ac255，C++20 <format> 20 成员）

- 20 成员：12 支持 + 7 DIFF + 1 拒绝（17-enable_nonlocking_formatter_optimization 是 C++23 实体（[format.formatter.locking]），-std=c++20 下三方一致拒（cc=1/1/1））
- HP 亲测 7 个 DIFF 探针（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）全部确认：
  - 01-formatter n01disabled：ftlc dc=1 cc=1 mc=1 ca=1 ma=1 vs gcc dc=0…ma=0 → **#1380**（godbolt Mhnd48sf1）
  - 05-basic_format_context n05locale：ftlc=1 gcc=0 clang=0 → **#1381**（locale() 缺失 + copy ctor 未 delete，MrvG33da1）
  - 07-basic_format_args n07defaultctor：ftlc=0 gcc=1 clang=1 → **#1382**（9avoad567）
  - 08-basic_format_string n08badspec：ftlc=0 gcc=1 clang=1 → known #995 item 2（open），不重提
  - 12-vformat n12overflow：ftlc 输出 accepted [7] vs gcc rejected → known #1043（open），不重提
  - 18-format_kind repro_min：ftlc=0 gcc=1 clang=1 → **#1383**（C++23 P2286R8 泄漏进 c++20，c3M3hP5Wc）
  - 20-formattable repro_min：ftlc=0 gcc=1 clang=1 → **#1384**（98o7bGPYP）
- 查重（API 现查）：formatter disabled specialization / format_context locale / format_args default constructor / format_kind C++20 / formattable C++20 全 0
- 5 条新 issue 均 open / nickhuang99 / 正文带 godbolt+Dedup；2 条 known（#995/#1043）不重提
- 结论：worker 交付真实；5 条新 issue（#1380–#1384）。

- 今日累计口径（2026-12-30 15:2x API 现查）：今日新建 issue 总数 = **133 条**（author=nickhuang99, created:2026-12-30）；取数与分解见 ../../NUMBERING.md。
