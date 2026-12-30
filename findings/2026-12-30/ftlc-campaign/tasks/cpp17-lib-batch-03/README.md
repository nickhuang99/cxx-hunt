# cpp17-lib-batch-03 — FTLC C++17 库特性三方实测（14 条）

来源：cppreference `compiler_support/17.html` library 表（raw: `../../matrix/cpp17-lib-raw.tsv`），本批 14 条
（`../cpp17-lib-batch-03.features.txt`）。

- 三方：ftlc 0.5.5 (`FTLC_NOCACHE=1`, 独立沙盒) / gcc 16.2.0 / clang 23.1.7，`-std=c++17 -O0`
- 复现：`python3 run_batch.py [feature-id...]`（逐命令见每个 `<id>/cmd.txt`；每目录自带 `case.cpp` 与可选 `probe*.cpp` / `repro*.cpp` / `neg_*.cpp`）
- 汇总：`batch-result.tsv`（14 行、无表头、9 列：feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note）
- 判定四态：支持 / 拒绝 / ftlc-unsupported / DIFF（gcc=clang 但 ftlc 异）

结果：13 支持 + 1 DIFF（P0295R0 `std::gcd/std::lcm` 接受 `bool` 参数 → known #1046，no new issue）。
FTM 值差异（`__cpp_lib_string_view` 201606 vs 201803、`__cpp_lib_enable_shared_from_this`/`__cpp_lib_addressof_constexpr`/`__cpp_lib_incomplete_container_elements` 缺失）属 known #701，不单独立 issue。
