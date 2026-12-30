# cpp20-lib-batch-04 — FTLC C++20 库特性实测（19 features: cpp20-lib-raw.tsv 第 61-79 行）

- 三方：ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7（clang 用 GCC 16.2.0 libstdc++ 头，`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` + x86_64-pc-linux-gnu 子目录；`/usr/include/c++/11` 缺 `<format>`，会假阴性）
- 标准：`-std=c++20 -O0`；`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run 用 `/tmp/ftlc-worker-tNXMzh`）；所有中间文件只在沙盒内
- 脚本：`run3c20lib.sh <case.cpp>`（单例三方矩阵）
- 汇总：`batch-result.tsv`（19 行 9 列，无表头）：`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`
- 每 feature 目录：`case.cpp`（穿透性正例）、`result.txt`（矩阵+输出）、`verdict.md`（判定+依据）、`cmd.txt`、`neg_*.cpp`（边界/反例探针）
- 4 条 DIFF 另有 `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md`：
  03-p0408r7 (basic_stringbuf 特化缺 (stringbuf&&, allocator) 构造 — 新 issue)
  10-p0426r1 (constexpr std::string 越界下标被接受 — 新 issue)
  17-p0883r2 (static_assert(atomic::load()) 只警告跳过 — 建议并入 #410 家族)
  19-p0586r2 (cmp_equal(bool,1) 被接受 — 并入已报 #1121，不新开 issue)

## 结果概览（19 = 15 支持 + 4 DIFF + 0 拒绝/unsupported）

| verdict | count | slugs |
|---|---|---|
| 支持 | 15 | 01 02 04 05 06 07 08 09 11 12 13 14 15 16 18 |
| DIFF | 4 | 03 10 17 19 |

FTM 差异（known #701，不重报）：`__cpp_lib_format` ftlc 201907L vs gcc 202304L；`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L；`__cpp_lib_constexpr_string` ftlc 未定义（gcc/clang 201907L）。
