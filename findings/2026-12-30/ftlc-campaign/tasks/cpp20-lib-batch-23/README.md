# cpp20-lib-batch-23 — FTLC C++20 algorithm/ranges 20 条成员实测

- 口径：`-std=c++20 -O0`，ftlc 0.5.5（`FTLC_NOCACHE=1`，源码 HEAD `04df8fc49ed8`）/ gcc 16.2.0 / clang 23.1.7（gcc16 头 + `-lstdc++`）。
- 20 成员：partition_copy / stable_partition / partition_point / stable_sort / partial_sort / partial_sort_copy / is_sorted / is_sorted_until / nth_element / lower_bound / upper_bound / equal_range / binary_search / includes / set_union / set_intersection / set_difference / set_symmetric_difference / merge / inplace_merge。
- 依据：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/<name>.html`（20 页全部存在）+ ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.partitions] / [alg.sort] / [alg.nth.element] / [alg.binary.search] / [alg.set.operations] / [alg.merge]）。
- 方法：
  - `run_batch.py` 一次跑完 20 特征 × case.cpp × 三方（沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，全部中间文件在沙盒内），写 `<slug>/result.txt` 与 `<slug>/cmd.txt`；单特征复跑：`python3 run_batch.py <slug> [<slug> ...]`。
  - `gen_verdicts.py` 从 `result.txt` 的真实数值生成 `<slug>/verdict.md` 与 `batch-result.tsv`（20 行 × 9 列）。
- 结果：**20/20 支持**（三方 cc=0 run=0 stdout md5 完全一致）；0 拒绝 / 0 ftlc-unsupported / 0 DIFF → 无 issue-draft、无 GitHub 查重。
- 第一版用例的两处错误（已纠正后重跑，见 01 / 06 的 result.txt）：
  - `01-ranges-partition_copy`：把 projection `&P::k` 当作元素变换用（copy 到 `array<int,2>`）；实际上 C++20 的 `projection` 只喂给谓词，被拷贝的元素类型不变（`indirectly_copyable<P*, int*>` 不成立），三方一致 cc=1（概念拒绝，正确行为）。改成 `array<P,2>` 输出后三方一致。
  - `06-ranges-partial_sort_copy`：第一版写了 `r - out.begin()`；C++20 返回 `in_out_result{I1, I2}`（不是迭代器），应取 `r.out` / `r.in`。注意 ranges 版 `partial_sort_copy` 有两个 projection（Proj1/Proj2）。
- FTM：`__cpp_lib_ranges` ftlc=201911L vs gcc=clang=202110L（known #701 族，只记备注不新报）；`__cpp_lib_constexpr_algorithms` 三方 201806L。
