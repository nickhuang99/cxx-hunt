# HP 验收 · cpp23-lib-batch-11（task 01a2c5c6-a22c-78a2-978b-62cc2c3c99ea，C++23 ranges 剩余 20 成员）

- 20 成员：12 支持 + 8 DIFF（4 个新 issue + 1 known）
- HP 亲测 8 个 DIFF repro（-std=c++23 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）全部确认：
  - 04-ranges-range-adaptor-closure/repro_min：ftlc=0 gcc=1 clang=1 → **#1396**（range_adaptor_closure<D> 无约束，接受 const Cl / int；godbolt T4cY47jGM）
  - 06-ranges-stride-view + 07-ranges-cartesian-product-view：ftlc=1 gcc=0 clang=0 → 合并 **#1397**（两个 C++23 类模板不可命名，同族 #1366；abf3Tfarz）
  - 08-vi-cbegin + 09-vi-cend：ftlc=1 gcc=0 clang=0 → 合并 **#1398**（view_interface 缺 cbegin/cend；E3GdeY3od）
  - 11-contiguous-range：ftlc=1 gcc=0 clang=0（static_assert(!contiguous_range<vector<bool>>) 失败）→ 根因 known **#274**（vector<bool> 字节存储，docs/differences.md:85）→ 不重提
  - 12-chunk-outer-iterator + 13-chunk-inner-iterator：ftlc=1 gcc=0 clang=0 → 合并 **#1399**（缺 default_sentinel 比较；asT4E8enh）
- 查重（API 现查）：range_adaptor_closure→1(#701)；view_interface cbegin→0；stride_view→0；cartesian_product_view→1(#804 不同缺陷)；chunk_view default_sentinel→0；vector<bool> contiguous→0
- 注意：#1395 是 durjay 新建的（-freuse-memory feature request），不是我们
- 今日累计口径 API：见 ../../NUMBERING.md
- 结论：worker 交付真实；4 条新 issue（#1396–#1399），1 条归 known #274。
