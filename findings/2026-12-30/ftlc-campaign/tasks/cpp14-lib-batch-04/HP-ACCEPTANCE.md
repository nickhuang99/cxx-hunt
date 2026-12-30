# HP 验收 · cpp14-lib-batch-04（task 01a2c644-6651-76b0-85f8-aa6cc9350aa5，C++14 库续 20 成员）

- 20 成员：14 支持 + 6 DIFF（全部归 known / 已修 / designed，**0 新 issue**）
- HP 亲测（-std=c++14 -O0，0.5.5 / 0.5.6 / gcc 16.2）：
  - 09 make_reverse_iterator / 11 rbegin-crbegin / 13 rend-crend：worker 0.5.5=1 gcc=0（`make_reverse_iterator(v.end())` 类型 ≠ `v.rbegin()`，返回 `__ftl_rev<int>`）→ **#32 已修复**；HP 实测 0.5.6 stage1=0（与 gcc 一致），说明 0.5.6 已修，#32 closed
  - 19 reverse_iterator：`reverse_iterator<NotIter>` 被接受（5=0 6=0 gcc=1）→ **known #421**（open，惰性模板解析）
  - 07 `<shared_mutex>` 负例（`shared_mutex` 在 c++14 被接受）与 16 `__cplusplus` 202302L → documented std-mode（docs/differences.md:33-35；#16/#1329 家族），不提交
- 查重：API 现查 #32 closed / #421 open 确认。
- 结论：worker 交付真实；0 新 issue。
