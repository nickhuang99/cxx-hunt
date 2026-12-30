# HP 验收 · cpp23-lib-batch-19（task 01a2c666-5bce-71d1-b21e-f21552651098，C++23 ranges 20 成员）

- 20 成员：16 支持 + 4 DIFF（3 新 + 1 既有）→ **3 条新 issue #1593、#1594、#1595**
- HP 亲测（-std=c++23 -O0，ftlc 0.5.5 / 0.5.6 / gcc 16.2.0 / clang 23.1.7+gcc16 头）：三个 min 复现全部 ftlc55=1、ftlc56=1、gcc=0、clang=0，gcc 运行输出 n=4 / base=A / cmp=-1
  - **#1593** cartesian_product_view::iterator 缺 operator==(iterator, default_sentinel_t)（P2540R1），godbolt MxWedaqa3
  - **#1594** chunk_view::inner-iterator（input-range 版）缺 base() 成员（ranges.hpp:1481-1507），godbolt vMK47jza3
  - **#1595** chunk_view::iterator（forward 版，__stride_it）缺 operator<=>（只有 operator< + 宏），godbolt a4s7zj643
- 17-slide-sentinel-operator-cmp → known #1522（slide_view 假 common_range），不重提
- 结论：worker 交付真实；3 条新 issue 正文含 godbolt 短链 + Dedup。
