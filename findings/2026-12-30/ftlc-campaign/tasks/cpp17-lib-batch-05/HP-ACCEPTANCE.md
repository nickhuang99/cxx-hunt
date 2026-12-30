# HP 验收 · cpp17-lib-batch-05（task 01a2c583-ef8f-7ee9-bcff-2078b15d4c21，filesystem 20 成员）

- 20 成员：18 支持 + 2 DIFF
- HP 亲测（-std=c++17 -O0，ftlc / gcc 16.2.0 / clang 23.1.7 三编译）：
  - 02-filesystem-error/probe_noexcept.cpp：ftlc=1（static assertion failed）gcc=0 clang=0 → 真 DIFF → 新 issue **#1364**（godbolt afrdsnfeG）
  - 13-file-time-type/probe_is_clock.cpp：ftlc=0 gcc=1 clang=1（std::chrono::is_clock 是 C++20）→ 真 DIFF（newer-standard leak 家族 #1330/#1329/#1233 同族不同符号）→ 新 issue **#1365**（godbolt 7bfb9o5Ye）
- 查重（API 现查）：filesystem_error=0 / "copy constructor" noexcept=4 全无关 / is_clock=0
- 两条新 issue 均 open、nickhuang99、正文含 godbolt+Dedup 节。
- 结论：worker 交付真实；2 条新 issue（#1364/#1365）。
