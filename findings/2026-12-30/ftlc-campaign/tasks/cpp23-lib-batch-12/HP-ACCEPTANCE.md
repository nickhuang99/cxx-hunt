# HP 验收 · cpp23-lib-batch-12（task 01a2c5c6-a798-7a53-880e-fb02e581b0dc，C++23 utility 20 成员）

- 20 成员：17 支持 + 3 DIFF
- HP 亲测（-std=c++23 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 05-hash-stacktrace_entry/repro_min.cpp：ftlc=1 gcc=0 clang=0（std::hash 无特化）→ **#1386**（合并 05+06 同根因：hash<stacktrace_entry> 与 hash<basic_stacktrace> 两条特化缺失，godbolt ja9jn6c5j）
  - 06-hash-basic_stacktrace 同上 → 归 #1386
  - 17-forward/repro_min.cpp：ftlc=1 gcc=0 clang=0（decltype(std::forward<const int&>(ci)) 得 const int 而非 const int&）→ **#1387**（godbolt Tn6Y8hbd4）
- 查重（API 现查）：hash stacktrace→1(#701)；stacktrace_entry→1(#1251 不同符号)；forward const int& 30 条无同题；std::forward decltype 9 条无同题
- 今日累计 issue 口径 133（见 ../../NUMBERING.md）；本条 +2 = 135（API 下一轮现算）
- 结论：worker 交付真实；2 条新 issue（#1386/#1387）。
