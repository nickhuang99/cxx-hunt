# p2443r1-chunk-by — views::chunk_by (P2443R1)

**判定：支持**

- **规范**：cppreference `ranges/chunk_by_view.html`；P2443R1。
- **为什么引入**：按谓词把相邻等价元素切成子范围。
- **正例**：case.cpp：{1,1,2,2,2,3,1} chunk_by(equal_to{}) 得 2:1 3:2 1:3 1:1；空 range 0 组；单元素 1 组；三方 cc=0 run_rc=0 md5 6b94cd7d3c272cb7f8d039e360bc76ed 一致。
- **边界/负例**：空 range 与单元素边界三方一致。
- **FTM**：`__cpp_lib_ranges_chunk_by` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
