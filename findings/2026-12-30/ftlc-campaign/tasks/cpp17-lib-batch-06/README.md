# cpp17-lib-batch-06 — FTLC C++17 库成员三方实测（20 条）

来源：cppreference `compiler_support/17.html` library 表（raw: `../../matrix/cpp17-lib-raw.tsv`），本批 20 条
（`../cpp17-lib-batch-06.features.txt`）。注：`std::as_const` / `optional` / `any` / `variant` / `make_from_tuple`
在 batch-01/02/03 已有同名条目；本批按 features 清单逐条实测，不复用旧结论，数值全部来自本次运行。

- 三方：ftlc 0.5.5 (`FTLC_NOCACHE=1`, 独立沙盒) / gcc 16.2.0 / clang 23.1.7，`-std=c++17 -O0`
- 复现：`python3 run_batch.py [feature-id...]`（逐命令见每个 `<id>/cmd.txt`，每目录自带 `case.cpp` 与负例/最小复现 `*.cpp`）
- 汇总：`batch-result.tsv`（20 行、无表头、9 列：feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note）
- 判定四态：支持 / 拒绝 / ftlc-unsupported / DIFF（gcc=clang 但 ftlc 异）

## 结果
- **19 支持**：`case.cpp` 三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 见 note / `result.txt`）。
- **1 DIFF**：`as_const` — 正例三方一致；最小复现 `repro_deleted_unevaluated.cpp`
  （`void f(int) = delete; static_assert(sizeof(decltype(f(0))) == 1, "");`）
  gcc=clang=cc1 `use of deleted function` / `call to deleted function`，**ftlc cc=0 run=0 静默接受**；
  std::as_const 实例 `repro_as_const_unevaluated.cpp` 同。
  根因 `src/front/parse_decls.cpp:2350` `Parser::static_assertion()` 条件在 `softly` 内解析吞错，
  只在 `sure_fail_` 时重解析 → 是 **known #410（open）** 的新实例 → **no new issue**，
  见 `as_const/issue-draft.md`、`as_const/dedup-search.txt`。
- FTM 宏：`__cpp_lib_raw_memory_algorithms` ftlc 未定义（gcc/clang `201606L`）属 known #701，不单独立 issue。
  其余 8 个相关宏（as_const 201510、optional/any 201606、variant 202102、apply 201603、make_from_tuple 201606、
  memory_resource 201603）三方一致；`__cpp_lib_aligned_alloc` 三家都未定义。

## 目录
每个 feature 一个子目录：`case.cpp` + `cmd.txt` + `result.txt` + `verdict.md`；
`as_const/` 另有 `neg_assign.cpp`、`neg_nonconst_ref.cpp`、`repro_deleted_unevaluated.cpp`、
`repro_as_const_unevaluated.cpp`、`issue-draft.md`、`dedup-search.txt`。

## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
