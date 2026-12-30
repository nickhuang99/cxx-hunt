# HP 验收 · cpp23-lib-batch-15（task 01a2c61a-dbe8-7498-9816-f781494a42d8，C++23 ranges 20 成员）

- 20 成员：14 支持 + 6 DIFF → **3 条新 issue #1520 / #1521 / #1522**（13/14/18/19 四条 DIFF 同根因归并；07 归 known #1367）
- HP 亲测（-std=c++23 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - **#1520**（godbolt M8n875YnY）：`values_view<std::map<int,int>>` ftlc cc=0、gcc/clang=1 → 缺 view<V> 约束
  - **#1521**（aTG3cez8a）：`enumerate_view::iterator` 无 `base()`，`*it.base()` ftlc=1（gcc/clang 输出 2）→ C++23 [range.enumerate.iterator] 要求 `base()`
  - **#1522**（3d8fWfeEe）：FwdRange（forward、非 common 非 sized）下 `slide_view`/`adjacent_view`/`adjacent_transform_view` 的 `common_range` ftlc=1、gcc/clang=0；同族 #833/#1367/#1368 未列这三者（合并 batch 内第 1/13/14/18/19 五条）
  - 07 enumerate-view-sentinel 归 known #1367，不重提；06 的 5/6 版本行为相同
- 查重：values_view→0、views::values→3 无关、enumerate_view base→1(#1367 不同缺陷)、slide_view→0、adjacent_view common_range→0、common_range non-common→4(#833/#1367/#1368/#1127 同族未列这三 view)
- 结论：worker 交付真实；3 条新 issue 正文含 godbolt 短链 + Dedup。
