# HP 验收 · C++26 lib batch-01 (task 01a2c4f9-e2d9-7976-bfce-69a7d393bdaf)

- 21 features: 5 支持 / 3 拒绝(rcu,hazard_pointer,is_within_lifetime) / 1 拒绝(weak_ptr unordered key) / 12 DIFF (worker 报)
- HP 亲自复现（-std=c++26 -O0，ftlc 0.5.5 / gcc 16.2.0；clang 23.1.7 用 libstdc++-11 头多为次要）:
  - 01 charconv operator bool: ftlc=1 gcc=0 → **#1338** WKze6hjz4
  - 02 text_encoding 缺失: ftlc=1 gcc=0 → **#1339** ar8hjzMj5
  - 03 to_string double: ftlc "0.100000" gcc "0.1" → **#1340** dTaMaqeje
  - 04 check_dynamic_spec 缺失: ftlc=1 gcc=0 → **#1341** jernTa45s
  - 06 chrono hash 缺失: ftlc=1 gcc=0 → **#1342** s6hMh3P4T
  - 09 std::projected<int*,int> 被接受: ftlc=0 gcc=1 → **#1343** 5ndcTWsdz
  - 12 member variant::visit 混合返回: ftlc=0 gcc=1 → **dup #998 section 2 同根**, 已给 #998 留 comment 8210674224（不重提）
  - 14 heterogeneous try_emplace 缺失: ftlc=1 gcc=0 → **#1344** Y87oWcf4f
  - 16 native_handle 缺失: ftlc=1 gcc=0 → **#1345** fxh6M5657
  - 17 stringbuf string_view ctor: ftlc=1 gcc=0 → **#1346** zon3c3Y74
  - 18 bitset string_view ctor: ftlc=1 gcc=0 → **#1347** 9Gr5fYe8z
- 查重: 10 条无精确命中（#701 FTM 无关）
- 结论: worker 交付真实，10 条新 issue #1338–#1347 + 1 comment 关闭本条。
