# HP 验收 · cpp23-lib-batch-07（task 01a2c583-f03b-7375-af56-9f4db78ad7a5）

- 20 成员：19 支持 + 1 DIFF（flat-multimap-uses-allocator）
- HP 亲测（-std=c++23 -O0）：
  - min/min.cpp：ftlc cc=0 run=1 输出 `flat_multimap=0 flat_map=0 flat_set=0 flat_multiset=0`；gcc 16.2.0 cc=0 run=0 输出 `...=1` 四个 → 真 DIFF
  - 抽查 flat-map case.cpp：ftlc=0 gcc=0
- 查重（API 现查）: `repo:rysana-os/ftlc uses_allocator`=0、`flat_map allocator_type`=0 → 无重复
- 提交新 issue **#1361** https://github.com/rysana-os/ftlc/issues/1361 （正文含 godbolt 短链 https://godbolt.org/z/9hP5Mecn8 + Dedup 节）
- 结论：worker 交付真实；1 条新 issue（#1361）。
