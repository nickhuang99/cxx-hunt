# cpp20-lib-batch-05 — FTLC C++20 `<format>` 成员实测（20 features）

- 清单：`../cpp20-lib-batch-05.features.txt`（20 行）；brief：`../cpp20-lib-batch-05.brief.md`
- 三方：ftlc 0.5.5 (FTLC_NOCACHE=1，/mnt/sda2/clangdev/ftlc/bin/ftlc) / gcc 16.2.0 (/mnt/sda1/gccdev/install/bin/g++) / clang 23.1.7 (/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23，用 GCC 16.2.0 libstdc++ 头 `-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` + `x86_64-pc-linux-gnu` 子目录 + `-L/mnt/sda1/gccdev/install/lib64 -lstdc++`)
- 标准：**`-std=c++20 -O0`**；`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run 用 `/tmp/ftlc-worker-0CbERu`）；所有中间文件只在沙盒内
- 每 feature 目录：`case.cpp`（穿透性正例）、`cmd.txt`（复现命令）、`result.txt`（矩阵+三方 rc+stdout md5）、`verdict.md`（判定+依据）、`n*.cpp`（边界/反例探针）
- 7 条 DIFF 另有 `repro_min.cpp` + `dedup-search.txt` + `issue-draft.md`
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`

## 结果概览（20 = 12 支持 + 1 拒绝 + 7 DIFF）

| verdict | count | slugs |
|---|---|---|
| 支持 | 12 | 02 03 04 06 09 10 11 13 14 15 16 19 |
| 拒绝 | 1 | 17 |
| DIFF | 7 | 01 05 07 08 12 18 20 |

### 7 条 DIFF

| # | slug | 类型 | ftlc vs gcc/clang | 归属 |
|---|---|---|---|---|
| 01 | formatter | disabled `formatter<T>` 的 5 个 trait 全为 true | 反例 cc=0/0/0，输出 `dc=1 cc=1 mc=1 ca=1 ma=1` vs `0 0 0 0 0` | 新 issue（#1263 同族不同症状） |
| 05 | basic_format_context | `ctx.locale()` 缺失（rejects-valid）；另 `is_copy_constructible_v<format_context>` ftlc=1 vs 0 | 反例 gcc/clang cc=0，ftlc cc=1 `no member function named 'locale'` | 新 issue |
| 07 | basic_format_args | `std::format_args a{};` 被接受（应 ill-formed） | 反例 cc=1/1/0 | 新 issue |
| 08 | basic_format_string | `std::format_string<int> fs("{:s}")` 不校验（非 consteval） | 反例 cc=1/1/0 | 同根因 OPEN #995（建议补充到 #995） |
| 12 | vformat | 溢出 arg-id `{18446744073709551616}` 被接受输出 `[7]` | 反例 cc=0/0/0，gcc/clang `rejected`，ftlc `accepted [7]` | 同根因 OPEN #1043（建议补充到 #1043，-std=c++20 同样复现） |
| 18 | format_kind | C++23 `std::format_kind` 泄漏进 -std=c++20 | 反例 cc=1/1/0，输出 kind=3 | 新 issue（版本门家族 #1365/#1301/#1233） |
| 20 | formattable | C++23 `std::formattable` 概念泄漏进 -std=c++20 | 反例 cc=1/1/0 | 新 issue（同上家族） |

### 拒绝（1）

- **17 enable_nonlocking_formatter_optimization**：C++23 实体（[format.formatter.locking]）。在 -std=c++20 下三方一致拒绝 `cc=1`。附 `n17c23.cpp` 用 `-std=c++23` 复测：gcc/clang cc=0 `nl=1`，ftlc 仍 cc=1 → C++23 覆盖缺口（note，不属本批 -std=c++20 判定 DIFF）。
- **18/20** 与 17 同属 C++23 实体；但 -std=c++20 下 gcc/clang 拒而 ftlc 收（泄漏），故判 DIFF。

## FTM（known #701，不重报）

- `__cpp_lib_format`：ftlc 201907L vs gcc/clang 202304L；gcc/clang 另有 `__cpp_lib_format_uchar` 202311L（ftlc 无）；ftlc 另定 `__cpp_lib_formatters` 202302L。
- ftlc -std=c++23 未定义 `enable_nonlocking_formatter_optimization`。

## 查重

GitHub issue dump 500 条（#871..#1370，2026-12-30 拉取）+ 匿名 search API（部分查询受 10 req/min 限流，成功查询见各 `dedup-search.txt`）。同根因归并：08→#995、12→#1043；新候选 4 条：01、05、07、18、20（其中 18/20 属版本门家族）。
