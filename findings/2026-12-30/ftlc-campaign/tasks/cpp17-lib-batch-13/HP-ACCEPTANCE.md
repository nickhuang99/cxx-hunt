# HP 验收 · cpp17-lib-batch-13（task 01a2c666-5a99-76bc-a32f-7b5f632eb797，C++17 utility 20 成员）

- 20 成员：12 支持 + 8 DIFF（全部同根 = 版本门缺失 / 既有）→ **2 条新 issue #1581、#1582**
- HP 亲测（-std=c++17 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7+gcc16 头）：04-to-chars-result/repro_min、11-monostate/repro_min、15-visit/repro_min、15-visit/probe_visit_r 四例全部 ftlc=0、gcc=1、clang=1
- 归并：
  - **#1581** = to_chars_result/from_chars_result operator==（C++20）+ monostate/variant operator<=>（C++20）在 -std=c++17 下被接受，godbolt vMTeqM7qh
  - **#1582** = variant::visit 成员（C++26 P2637R3）+ std::visit<R>（C++20 P0655R1）在 -std=c++17 下被接受，godbolt 19j7j9W1T
  - 01-launder → known #1552；07-chars_format（chars_format/errc scoped enum 隐转 int）→ known #1292；16-holds_alternative → known #1003
- 查重：#1044 等无关；to_chars_result→#1338（不同）、monostate→#860、variant::visit→#998/#328，均未报「-std=c++17 下被接受」
- 结论：worker 交付真实；2 条新 issue 正文含 godbolt 短链 + Dedup。
