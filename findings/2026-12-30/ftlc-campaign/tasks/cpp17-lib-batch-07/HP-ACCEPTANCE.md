# HP 验收 · cpp17-lib-batch-07（task 01a2c583-efe6-72de-a3b1-efe3009ce50b，container 20 成员）

- 20 成员：16 支持 + 4 DIFF
- HP 亲测（-std=c++17 -O0，ftlc / gcc 16.2.0）：
  - 03-set-deduction-guides/repro_min.cpp：ftlc=1 gcc=0（4 参数推导指南缺失）→ **新 issue #1369**（同族含 multiset #08 与 multimap #18，三目录合并一条），godbolt 57v87cxv5
  - 12-vector-deduction-guides/repro_min.cpp（`std::vector v{1, 2.0}`）：ftlc=1 gcc=0 → 真 DIFF；probe_a `{1,2.0}` ftlc=1 gcc=0 / probe_b `{2.0,1}` ftlc=0 gcc=1 双向 → **新 issue #1370**（godbolt 9vqfsoGfs / ocPro57EW）
  - 注：worker 的 result.txt 写 repro_min_b 的 gcc_cc=1 clang_cc=1 ftlc_cc=1（static_assert 失败），HP 实测 probe_b.cpp（不含 static_assert）ftlc=0 gcc=1 确认双向；issue 正文以 probe_b 为准
- 查重（API 现查）：deduction guide set=0 / "deduction guide" allocator=0 / CTAD initializer_list=0
- 结论：worker 交付真实；2 条新 issue（#1369/#1370）。
