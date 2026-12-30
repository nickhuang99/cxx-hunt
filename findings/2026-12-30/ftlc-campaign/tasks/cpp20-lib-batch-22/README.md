# cpp20-lib-batch-22 — FTLC C++20 algorithm/ranges 20 条成员实测

- 口径：`-std=c++20 -O0`，ftlc 0.5.5（`FTLC_NOCACHE=1`，源码 HEAD `04df8fc49ed8`）/ gcc 16.2.0 / clang 23.1.7。
- 方法：`run_batch.py` 一次跑完 20 特征 × (case.cpp + 探针) × 三方（沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，全部中间文件在沙盒内）；`gen_verdicts.py` 从 `result.txt` 的真实数值生成 `verdict.md` 与 `batch-result.tsv`。
- 结果：20/20 **支持**（三方 cc=0 run=0 stdout md5 完全一致）；0 拒绝 / 0 ftlc-unsupported / 0 DIFF。
- 探针（全部三方一致，除下列已知文档化差异）：
  - `17-ranges-shuffle/probe_seeded.cpp`、`18-ranges-sample/probe_seeded.cpp`：种子精确值与 gcc/clang 不同 → `docs/differences.md:73` 文档化差异（标准本就不固定 engine→排列/抽样序列），不判 DIFF、不新开 issue。
  - `17-ranges-shuffle/probe_list.cpp`：`std::list` 不满足 `random_access_iterator/permutable` → 三方一致 cc=1（概念拒绝，正确行为）。
  - `13-ranges-reverse/probe_constexpr.cpp`：constexpr 串用 reverse/rotate/fill_n/replace/unique/is_partitioned，三方 4342 一致。
  - `07-ranges-generate/probe_backinserter.cpp`：五个 copy 型 ranges 算法 + `std::back_insert_iterator`，三方一致。
  - `09/11/13/15/20` 的 `probe_list.cpp`：`std::list` forward-only/bidirectional 路径，三方一致。
- FTM：`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（known #701 族，只记备注）；`__cpp_lib_sample` 三方 201603L。
- 注意：C++20 的 `swap_ranges/fill/fill_n/generate_n/reverse/reverse_copy/rotate/rotate_copy` **没有 projection 形参**；`unique/unique_copy` 的 projection 在 comp 之后（第 3/第 4 形参）。第一版用例把 projection 误加在这些算法上，三方一致 cc=1（概念拒绝）——已按 cppreference 签名纠正。
