# HP 验收 · cpp20-lib-batch-18（task 01a2c61b-0ec9-7ace-9fb2-f169a1f18a14，C++20 chrono 20 成员）

- 20 成员：15 支持 + 5 DIFF（2 根因）+ 2 ftlc-unsupported（02 time_zone_link、03 leap_second）→ **2 条新 issue #1561 / #1563**
- HP 亲测（-std=c++20 -O0, TZ=UTC，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - **#1561**（godbolt e6ef9b389）：from_stream 无 utc_time/tai_time/gps_time/file_time 重载 —— 0.5.5=1 0.5.6=1 gcc/clang=0（合并 08/09/10/11 四条 DIFF）；无重载报 `no matching function for call`
  - **#1563**（Yrdo9dY5x）：from_stream(weekday) 对 %F / %Y-%j 日历日期设 failbit（ftlc `fail=1 wd=0`，gcc/clang `fail=0 wd=2 / fail2=0 wd2=1`）；ftlc chrono.hpp:1599 只看显式 weekday 转换符
- 查重：from_stream utc_time/tai/gps/file_clock/weekday/%F 全 0；weekday %j → closed #741 无关
- 结论：worker 交付真实；2 条新 issue 正文含 godbolt 短链 + Dedup 段。
