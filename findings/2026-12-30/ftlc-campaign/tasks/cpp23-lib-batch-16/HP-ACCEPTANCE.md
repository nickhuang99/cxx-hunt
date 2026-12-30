# HP 验收 · cpp23-lib-batch-16（task 01a2c61b-07c6-7be1-b1e3-664b60322303，C++23 container 20 成员）

- 20 成员：17 支持 + 1 拒绝（push_range 负例三方一致拒绝）+ 4 DIFF（2 根因）→ 0 新 issue
- HP 亲测（-std=c++23 -O0，0.5.5 / 0.5.6 / gcc 16.2）：
  - pq-formatter / formatter-std：priority_queue 的 std::format 失败（ftlc=1 gcc=0）、formattable=0 vs 1 → known **#1400**（我们今日提的适配器 formatter 缺失），不重提
  - flat-set-uses-allocator / flat-multiset-uses-allocator：uses_allocator<flat_*, allocator> = 0 vs gcc 1 → known **#1361** open，不重提
  - 0.5.6 行为同 0.5.5
- 结论：worker 交付真实；0 新 issue（4 DIFF 归 #1400 / #1361）。
