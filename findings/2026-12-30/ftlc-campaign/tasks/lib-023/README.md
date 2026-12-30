# lib-023 (wave-1 seg 2/8, batch 10) — FTLC C++20 header/concept 20 页三方实测

- 批次清单来源：`../matrix/untested-100-batches.tsv` 第 24 行 `lib-023  C++20  20  header/compare,…,concepts/invocable`。
- 口径：`-std=c++20 -O0`，ftlc 0.5.5（`FTLC_NOCACHE=1`，源码 HEAD `04df8fc49ed8`）/ gcc 16.2.0（`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）/ clang 23.1.7（gcc16 头 `-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）。
- 依据：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/<page>.html`（20 页全部存在，见 `features.py` 的 `page` 字段）。
- 跑法：`python3 run_batch.py`（8 并发，沙盒 `mktemp -d /tmp/ftlc-lib-lib-023-XXXXXX`，所有中间物只在沙盒）。复跑单个：`python3 run_batch.py <slug>`。
- 产出：20 个 slug 目录（`case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`）+ `batch-result.tsv`（9 列 × 20 行，无表头）。
- 结果：**19 支持 / 1 DIFF / 0 拒绝 / 0 ftlc-unsupported**。
  - DIFF：`15-feature-test` — `__cplusplus` 在 ftlc 恒为 `202302L`（gcc/clang 在 `-std=c++20` 为 `202002L`）→ 命中 known **#1619**（lib-081/02-header 已提），另 FTM 数值差异属 known #701；`repro_min.cpp` / `dedup-search.txt` / `issue-draft.md` 均写为 "NOT a new issue"。
- 备注（非 DIFF、不作断言）：`std::latch::max()` 在 ftlc 是 `LONG_MAX` 而 gcc/clang 是 `INT_MAX`（cppreference 未规定具体值，三方均 >= 1，故用例只断言 `>= 1`）；clang 的 `source_location::column()` 与 gcc/ftlc 不同（clang 报调用点起始列，gcc 报 `current()` 所在列），用例只断言 `column()>0`；`std::numbers::inv_sqrt2` 不存在（正确名 `inv_sqrtpi`）。
