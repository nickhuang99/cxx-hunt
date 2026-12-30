# HP 验收 · cpp20-lib-batch-13（task 01a2c5e9-b900-7332-81e6-a1de81b484b0，C++20 chrono 剩余 20 成员）

- 20 成员：16 支持 + 1 DIFF + 3 ftlc-unsupported（tzdb/tzdb_list/get_tzdb 时区数据库）
- HP 亲测（-std=c++20 -O0，ftlc 0.5.5/0.5.6 / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 08-last_spec/repro_min（`last_spec s = {};`）ftlc=0 gcc=1 clang=1；probe_aggr（`!is_aggregate_v<last_spec>`）ftlc=1 gcc=0 clang=0 → **#1402**（[time.cal.last] explicit 默认构造缺失，godbolt vc95oxqxP）
- 查重（API 现查）：last_spec=0 / "[time.cal.last]"=0
- 结论：worker 交付真实；1 条新 issue（#1402）。
