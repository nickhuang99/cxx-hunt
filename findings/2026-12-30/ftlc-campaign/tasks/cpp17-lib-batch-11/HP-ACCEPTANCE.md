# HP 验收 · cpp17-lib-batch-11（task 01a2c5c6-acfe-7002-a5ae-a053b68a09b3，C++17 memory 20 成员）

- 20 成员：18 支持 + 2 DIFF
- HP 亲测（-std=c++17 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 15-pointer-casts/probe_rvalue.cpp：三方都 cc=0，但 ftlc 运行输出 `b=1 d_empty=1` vs gcc/clang `d_empty=0` → 真 DIFF；probe_const_cast.cpp：ftlc=0 gcc=1 clang=1 → 合并 **#1393**（shared_ptr *_pointer_cast 的 C++20 rvalue 重载泄漏进 c++17 且真移动源 + const_pointer_cast 未查 const_cast 约束，godbolt 7K4xqqjzd / YWqo3Wqvz）
  - 20-raw-storage-iterator-base/probe_raw_storage_min.cpp：ftlc=1 gcc=0 clang=0（<memory> 完全没有 raw_storage_iterator）→ **#1394**（C++17 [depr.storage.iterator]，godbolt s5boo4cb1）
- 查重（API 现查）：raw_storage_iterator=0 / const_pointer_cast=0 / static_pointer_cast rvalue=0；相关 #993 不同缺陷
- 今日累计口径 API：见 ../../NUMBERING.md
- 结论：worker 交付真实；2 条新 issue（#1393/#1394）。
