# cpp23-lib-batch-11 — FTLC C++23 ranges 剩余 20 条（成员/特性）三方实测

环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）/ Linux 5.15.0-185-generic
口径：三方 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；中间文件全在 mktemp -d /tmp/ftlc-worker-XXXXXX 沙盒。

汇总：`batch-result.tsv`（20 行 9 列，无表头：slug / feature / paper / gcc_cc / clang_cc / ftlc_cc / run_same / verdict / note）。
每个 slug 目录含 case.cpp（穿透用例）、cmd.txt（覆盖三方 + repro 的完整命令）、result.txt（矩阵 + 逐字节输出 md5）、verdict.md（判定与依据）；
DIFF 另含 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿，待 HP 复核）、dedup-search.txt（GitHub 查重）。

结果：12 支持 + 8 DIFF（每个 slug 一条 DIFF，其中若干同根因）：
- 04-ranges-range-adaptor-closure — `range_adaptor_closure<D>` 没有 synopsis 的 `requires is_class_v<D> && same_as<D, remove_cv_t<D>>` 约束（ftlc ranges.hpp:2128）
- 06-ranges-stride-view — `std::ranges::stride_view` 不可命名（视图类只在 ftlc 内部叫 `__stride_view`；同 #1366 elements_of 类）
- 07-ranges-cartesian-product-view — `std::ranges::cartesian_product_view` 不可命名（同 #1366 类）
- 08-vi-cbegin — `view_interface<D>::cbegin()` 成员缺失（`__ftl_view_iface` 无 cbegin/cend，ranges.hpp:2062-2094）
- 09-vi-cend — `view_interface<D>::cend()` 成员缺失（同 08 同根因）
- 11-contiguous-range — `contiguous_range<std::vector<bool>>` 为 true（根因 known #274 / docs/differences.md:85，建议并入 #274）
- 12-chunk-outer-iterator — 输入范围 chunk_view 的 outer-iterator 无 `operator==(default_sentinel)` / 不模型 sentinel_for（ranges.hpp:1509-1539）
- 13-chunk-inner-iterator — 输入范围 chunk_view 的 inner-iterator 无 `operator==(default_sentinel)`（ranges.hpp:1481-1507；与 12 同根因，合并一 issue）

FTM（`-dM -E` 实测）：`__cpp_lib_ranges_stride`=202207L、`__cpp_lib_ranges_cartesian_product`=202207L、`__cpp_lib_ranges_chunk`=202202L、
`__cpp_lib_ranges_slide`=202202L、`__cpp_lib_ranges_join_with`=202202L 三方一致；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202302L（known #701，不重复报）。
