# lib-024 — matrix/untested-100-batches.tsv lib-024 行（20 页，C++20）

- 驱动：`../../../tools/libbatch.py`（复用，未改）；`gen_cases.py` 暴露 `STD="c++20"` + 20 项 CASES（slug, feature, paper, note, code）。
- 三方实测：ftlc 0.5.5 (04df8fc49ed8) `FTLC_NOCACHE=1` / gcc 16.2.0 / clang 23.1.7（libstdc++16 头），`-std=c++20 -O0`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`。
- 结果：20 行 9 列 `batch-result.tsv`，判定 19 支持（其中 11/12 为 verdict_override）+ 1 DIFF（14）。
- **override 说明（沿用 lib-011 惯例）**：11-…pointer_interconvertible_with_class、12-…corresponding_member 原始三方数据为 gcc cc=0 / clang cc=1 / ftlc cc=0；gcc==ftlc 输出逐字节一致（`1 0\n`，md5 fa1c53cfad89…）；clang 23.1.7 缺 `__builtin_is_pointer_interconvertible_with_class` / `__builtin_is_corresponding_member`（`probe_clang_builtin.cpp` 实测 clang=0 / gcc=1 / ftlc=1），而 libstdc++16 `<type_traits>` 按 `__has_builtin` 门控 → 属 clang+libstdc++16 组合限制，非 ftlc 差异。`batch-result.tsv` 第 4-6 列保留原始 cc 数据（0/1/0）。用 libbatch.py 复跑会重新给出 raw DIFF 判定（18/20 行与提交版一致），差异仅这两行。
- **唯一 ftlc DIFF：14-14-types-common-reference**：`std::common_reference_t<A,B>`（两个无关标准布局类，`common_reference<A,B>` 无 `type`）在 gcc/clang 被拒、ftlc 0.5.5 接受并给出 1 字节占位类型（`repro_min.cpp`、`repro_min_result.txt`）。查重：本地全量 1274 条 issue + GitHub search API 均无 `common_reference` 专项命中（API total 0），但同根因的 **#731（closed，`std::common_type_t<void,int>` 占位类型）** 在当前 ftlc 0.5.5 上仍可复现（`/tmp/i731.cpp` 实测打印 `0 0 0 0 / 0 0 / 1 1`）→ 记为 #731 家族成员，`dedup-search.txt` + `issue-draft.md` 已落盘（HP 复核后决定是否补评论/重开，worker 不自行提 issue）。
- 用例坑：`std::boolean-testable` 是 exposition-only 概念、不可命名（gcc/clang/ftlc 三方都拒）→ 改经 `std::predicate` 观测（Good / explicit bool / 坏 operator! 三种调用体）；`std::totally_ordered<OnlyLt>`（只有 operator<）三方均为 0，改用全序运算符集合类型作正例。
- 复跑：把本目录复制到 /tmp 沙盒后 `python3 tools/libbatch.py run <dir>`，18/20 行逐字节一致（另 2 行即上述 override）。
