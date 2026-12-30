# cpp23-lib-batch-12 — FTLC C++23 库特性实测（20 条，utility）

清单：`cpp23-lib-batch-12.features.txt`（20 条）。汇总：`batch-result.tsv`（无表头，20 行 × 9 列：
`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`）。

## 布局
- `<feature-id>/case.cpp` 穿透用例（-std=c++23 -O0 三方）
- `<feature-id>/cmd.txt` 完整复现命令
- `<feature-id>/result.txt` 三方 cc / run rc / stdout md5 / 错误首行 / FTM
- `<feature-id>/verdict.md` 判定（支持 / 拒绝 / ftlc-unsupported / DIFF）+ 依据 + 所用口径
- DIFF 者另附 `repro_min.cpp` + `issue-draft.md` + `dedup-search.txt`（05、06、17）
- `run3x.sh` 本批次三方对照脚本

## 环境与口径
ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic
- clang 23.1.7 用 **GCC 16.2.0 的 libstdc++ 头**（brief 指定：`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 …`），
  与 SANDBOX.md §4 的 `/usr/include/c++/11` 口径不同（c++11 头缺 C++23 库 → 假阴性）。本批按 brief 为准并逐条记录。
- gcc 链接 `<stacktrace>` 需 `-lstdc++exp`（run3x.sh 已带）。
- ftlc 一律 `FTLC_NOCACHE=1`；中间文件全在 `mktemp -d /tmp/ftlc-worker-XXXXXX` 沙盒。

## 结论
- 17/20 支持（三方 cc=0 run=0 stdout md5 相同）：01–04、07–16、18–20
- 3/20 DIFF（gcc=clang，ftlc 异）：
  - `05-hash-stacktrace_entry`：ftlc `std::hash<std::stacktrace_entry>` 无特化（rejects-valid）→ issue-draft
  - `06-hash-basic_stacktrace`：ftlc `std::hash<std::basic_stacktrace<A>>` 无特化（rejects-valid）→ issue-draft
  - `17-forward`：ftlc `std::forward<const int&>(ci)` 在 unevaluated 上下文中丢引用（decltype 得 `const int`）→ issue-draft（源码定位 sema_library.cpp:4042 finish_move lvalue_fwd）
- 0 条 拒绝 / ftlc-unsupported。
- FTM 差异（`__cpp_lib_expected` 202202L vs 202211L、`__cpp_lib_stacktrace` / `__cpp_lib_format_ranges` 缺失、`__cpp_lib_ranges` 201911L）属 known #701，不重报。
- 07–11 的 stacktrace 成员三方一致，但 ftlc `<stacktrace>` 为空壳（`current().size()==0`）属 batch-01 p0881r7-stacktrace 已知 DIFF（#1239），不重复报。
