# 10-lwg2285-make_reverse_iterator — 支持

**feature**：std::make_reverse_iterator · **paper**：LWG2285
- **规范/为什么引入**：LWG2285 为 `std::make_reverse_iterator` 增加（C++14）：由普通迭代器构造 `std::reverse_iterator<Iter>`。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/make_reverse_iterator.html`。
- **用例**：`case.cpp`：vector end/begin 构造、list（双向迭代器）、与 `std::copy`/`std::distance` 配合、指针 `arr+3`、`.base()` 核对。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `a7b9a41d431a1ebc4e7d35215cfa3def`（`first=4 second=3 dist=3 list=30,20 copy=4321 eq=1 arr=9,8 base=9`）一致 → **支持**。`q7`（返回类型 `is_same<decltype(make_reverse_iterator(a.begin())), reverse_iterator<...>>`）三方一致 `d=3 v=3`。
- **已知 #701**：`__cpp_lib_make_reverse_iterator` 在 ftlc 未定义（gcc/clang=201402L）— 已核实 issue **#701** 正文列在 43 个未定义宏之中，不重复报；功能实测可用。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
