# HP 验收 · cpp20-lib-batch-19（task 01a2c644-6681-77bc-8d1a-2d758c3fca88，C++20 memory 20 成员）

- 20 成员：19 支持（含 02 nothrow_concepts 支持）+ 3 DIFF → **2 条新 issue #1573 / #1574**
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - 01 assume_aligned：`assume_aligned<3>(&x)` ftlc=0 gcc/clang=1 → **known #1300**（open，我们今日提），不重提
  - **#1573**（godbolt 5z7fGYob5）：`unique_ptr<int> == / < / <=> unique_ptr<long>` ftlc=0 gcc/clang=1 → 比较运算符接受无关指针类型
  - **#1574**（vKvnKTMTn）：`shared_ptr<int> == / < / <=> shared_ptr<long>` ftlc=0 gcc/clang=1 同族
  - case.cpp 三方 md5 一致，DIFF 只在负例探针
- 查重：unique_ptr comparison distinct→0、unique_ptr<int> unique_ptr<long>→0、shared_ptr comparison distinct→0、smart pointer comparison unrelated→0；assume_aligned→1(#1300)
- 结论：worker 交付真实；2 条新 issue 正文含 godbolt 短链 + Dedup 段。
