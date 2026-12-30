# HP 验收 · cpp20-lib-batch-06（task 01a2c5a4-cd31-74c7-9d02-fc079645904a，C++20 <atomic> 20 成员）

- 20 成员：18 支持 + 2 DIFF
- HP 亲测（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头 -latomic）：
  - 01-atomic_ref/repro_min.cpp（非 trivially copyable T）ftlc=0 gcc=1 clang=1；probe_neg_atomic_ref_ref.cpp（T=int&）ftlc=0 gcc=1 clang=1 → 真 DIFF → 新 issue **#1375**（godbolt MnMvMEzbE / jvvWWjYo8）
  - 19-atomic_ctor/repro_min.cpp（static_assert(ai.load()==0)）ftlc=0 gcc=1 clang=1 → known 家族 #410/#888/#925/#1223，不重提
  - 正对照 01-atomic_ref/case.cpp、02-atomic_wait/case.cpp 三方 rc=0 一致
- 查重（API 现查）：atomic_ref trivially copyable=1(#1359 无关)、atomic_ref=4(#1358/#994/#1359/#1360 均无关)、相关 #1244 open（atomic<T> 同缺检查）
- 结论：worker 交付真实；1 条新 issue（#1375），#410 家族不重提。
