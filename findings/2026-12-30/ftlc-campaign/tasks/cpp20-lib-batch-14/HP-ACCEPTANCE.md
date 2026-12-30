# HP 验收 · cpp20-lib-batch-14（task 01a2c5e9-c5bc-7ef6-8c71-d189f9e8ff08，C++20 container 20 成员）

- 20 成员：18 支持 + 2 DIFF
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 stage1 / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 12-to-array/repro_min：ftlc=0 gcc=1 clang=1（[array.creation]/1 Mandates，运行 double free）→ **#1403**（godbolt 8qqs5e7xT）
  - 18-queue-spaceship/repro_min：ftlc=0 gcc=1 clang=1（[queue.ops]/7）→ **#1404**（godbolt MxW17j7x7）
  - 0.5.6 同样复现（5=0/6=0）
- 查重（API 现查）：to_array unique_ptr→0；queue operator<=>→6 不同缺陷；three_way_comparable queue→0
- 结论：worker 交付真实；2 条新 issue（#1403/#1404）。
