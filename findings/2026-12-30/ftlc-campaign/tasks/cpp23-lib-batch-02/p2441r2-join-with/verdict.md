# p2441r2-join-with — views::join_with (P2441R2)

**判定：支持**

- **规范**：cppreference `ranges/join_with.html`；P2441R2。
- **为什么引入**：把 range of ranges 的每个子范围之间插入分隔符并展平（views::join 无分隔符版的补全）。
- **正例**：case.cpp：vector<string> join_with(string_view(" "))、vector<vector<int>> join_with(views::single(0)) 得到 [1,2,0,3,0]、vector<string> join_with('-')；三方 cc=0 run_rc=0 md5 ea51bc54dad18556541305ad23d9c96b 一致（out=[hello world x] n=5 [12030] c=[a-b]）。
- **边界/负例**：空子范围 vv{..., {}} 也在上面覆盖（输出尾部 0），三方一致。
- **FTM**：`__cpp_lib_ranges_join_with` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
