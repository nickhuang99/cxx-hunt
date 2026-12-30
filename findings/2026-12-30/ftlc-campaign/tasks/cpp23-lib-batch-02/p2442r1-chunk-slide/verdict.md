# p2442r1-chunk-slide — views::chunk and views::slide (P2442R1)

**判定：支持**

- **规范**：cppreference `ranges/chunk_view.html`, `slide_view.html`；P2442R1。
- **为什么引入**：按固定窗口切分 range：非重叠（chunk）与滑动窗口（slide）。
- **正例**：case.cpp：chunk(3) 对 7 元素得 3/3/1 组、slide(3) 得 5 个窗口、chunk(10) 余 7、slide(10) 为空；三方 cc=0 run_rc=0 md5 4c308f0b0b2d5892e4c2a8a1a5440c47 一致。
- **边界/负例**：slide(10) 大于长度 → 0 个窗口（wide=[]），三方一致。
- **FTM**：`__cpp_lib_ranges_chunk` / `__cpp_lib_ranges_slide` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
