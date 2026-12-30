# p2440r1-ranges-iota-shift — ranges::iota / shift_left / shift_right (P2440R1)

**判定：支持**

- **规范**：cppreference `algorithm/ranges/iota.html`, `shift_left.html`, `shift_right.html`；P2440R1。
- **为什么引入**：把 std::iota 的迭代器接口与移位算法提升到 ranges 世界（range 版本 + 返回子范围）。
- **正例**：case.cpp：ranges::iota(w,1) 得到 1..5 且 out==w.end()、ranges::shift_left(v,2) 得 {3,4,5} 且返回子范围长度 3、shift_right(s,2) 得 {?,?,1,2,3}；三方 cc=0 run_rc=0 md5 a4b40b5d1d6287ad10aa556178874dbb 一致。
- **边界/负例**：未单独写负例。
- **FTM**：`__cpp_lib_ranges_iota` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
