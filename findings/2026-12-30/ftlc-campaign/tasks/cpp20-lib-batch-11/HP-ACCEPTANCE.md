# HP 验收 · cpp20-lib-batch-11（task 01a2c5c6-93a8-7050-b492-832ac8721eff，C++20 memory 20 成员）

- 20 成员：17 支持 + 3 DIFF（1 根因）
- HP 亲测（-std=c++20 -O0，ftlc / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 16/17/18 三个 repro_min.cpp（std::string 用 scoped_allocator_adaptor 构造）：ftlc=1 gcc=0 clang=0 → 合并 **#1390**（P0591R4 uses-allocator 路径，godbolt be7zTdaEr）
- 查重（API 现查）：scoped_allocator_adaptor=0 / uses_allocator_construction_args=0 / uses-allocator 15 条无关（#1361 是 flat_* uses_allocator）
- 今日累计口径 API：见 ../../NUMBERING.md
- 结论：worker 交付真实；1 条新 issue（#1390）。
