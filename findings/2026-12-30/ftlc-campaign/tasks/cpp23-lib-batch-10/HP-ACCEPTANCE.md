# HP 验收 · cpp23-lib-batch-10（task 01a2c5a4-dbc8-79f0-bccd-c4479ec9e502，C++23 string 20 成员）

- 20 成员（13 个不同成员，重复列各自独立探针）：10 支持 + 10 DIFF，归 5 个根因
- HP 亲测（-std=c++23 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - basic_string-assign_range/repro_min（subrange 参数）：ftlc=1 gcc=0 clang=0 → **#1376**（同根因 6 行 + wstring 4 个 range 成员缺失；godbolt 65MjxKj53）
  - basic_string-contains/repro_min（contains(0)）：ftlc=0 gcc=1 clang=1 → **#1377**（KcTbr3hKs）
  - basic_string-insert/repro_min（insert(const_iterator,const string&) 不存在）：ftlc=0 gcc=1 clang=1 → **#1378**（fxPY84KW3；附 vector::insert(int,value) SIGSEGV）
  - basic_string-insert_range/repro_min（insert_range(0,v) 编译过后运行 abort）：ftlc=0 gcc=1 clang=1 → **#1379**（eKM9WjMjj）
  - basic_string-append_range 归 #1376（subrange 行 + wstring append_range 两处同族）
  - basic_string-insert_range 的 case.cpp 主子串三方 md5 一致（5b3dbbde）——DIFF 在 neg/repro 行
- 查重（API 现查）：assign_range=0 / subrange string=0 / string insert_range=0 / wstring append_range=0 / containers_ranges=0；contains 26 条无重叠
- 4 条新 issue 均 open / nickhuang99 / 正文带 godbolt+Dedup；#701（__cpp_lib_containers_ranges 未定义）不重提
- 结论：worker 交付真实；4 条新 issue（#1376–#1379）。

- 今日累计口径（2026-12-30 15:2x API 现查）：今日新建 issue 总数 = **133 条**（author=nickhuang99, created:2026-12-30）；取数与分解见 ../../NUMBERING.md。
