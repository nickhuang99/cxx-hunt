# HP 验收 · cpp20-lib-batch-12（task 01a2c5c6-9ad0-7097-96dc-5e88bbd68cf2，C++20 ranges 20 成员）

- 20 成员：13 支持 + 7 DIFF（2 个根因）
- HP 亲测（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 03-ranges-cbegin/repro_min.cpp（非 const-only range 被 cbegin 接受）：ftlc=0 gcc=1 clang=1 → **#1388**（cbegin/cend/crbegin/crbegin/cdata 4 行同根因 __ftl_pconst，godbolt 5vG55fq6f）
  - 06-ranges-rend/repro_min.cpp（rend 先于 rbegin）：ftlc=1 gcc=0 clang=0 → **#1389**（顺序依赖查找/memoize bug，同 crend/crbegin，godbolt zP9eWKxW9）
  - 08-ranges-crend 同 #1389；04/07/13 同 #1388
- 查重（API 现查）：ranges::cbegin=0 / ranges::rend=0 / ranges cbegin non-const=0 / rbegin array=1(#701)
- 今日累计口径 133（见 ../../NUMBERING.md）
- 结论：worker 交付真实；2 条新 issue（#1388/#1389）。
