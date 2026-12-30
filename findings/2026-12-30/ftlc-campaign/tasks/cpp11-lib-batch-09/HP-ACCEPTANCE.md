# HP 验收 · cpp11-lib-batch-09（task 01a2c61a-c929-7384-a439-d405742623bc，C++11 container 20 成员）

- 20 成员：15 支持 + 5 DIFF（3 根因）→ **3 条新 issue #1494 / #1495 / #1496**
- HP 亲测（-std=c++11 -O0，0.5.5 / 0.5.6 / gcc 16.2）五条 min_repro 全部复现：ftlc 0.5.5=0 0.5.6=0 gcc=1
  1. **#1494**（godbolt ToEK6f8TY）：-std=c++11 下 unordered_set::contains（C++20）、unordered_multiset::extract/merge、unordered_map::try_emplace（C++17）全被接受 → 版本门缺失（同族 #1371/#1373/#1413/#1414/#1415，此为 c++11 面）
  2. **#1495**（bKrc5znez）：std::tuple_element<3, std::array<int,2>> 越界索引无诊断并得 int；gcc/clang static_assert "array index is in range"；pair 越界 ftlc 会拒，缺口仅 array 特化
  3. **#1496**（dcsWM8M1x）：set<int>::emplace("text") 被接受且运行插入垃圾 int 并 size=1（错误数据而非仅缺诊断）
- 查重：各 query API 现查均 0 相关（见 td_a/b/c.md Dedup 段与目录内 dedup-search.txt）
- 结论：worker 交付真实；3 条新 issue 正文含 godbolt 短链 + Dedup 段。
