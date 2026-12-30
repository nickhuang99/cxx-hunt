# HP 验收线索 · cpp20-lib-batch-05（C++20 `<format>` 成员 20 条）

- 汇总：`batch-result.tsv`（20 行 9 列）· 概览：`README.md` · 每例 `result.txt` / `verdict.md` / `cmd.txt`
- 标准 `-std=c++20 -O0`；沙盒 `/tmp/ftlc-worker-0CbERu`

## 待 HP 复核的 7 条 DIFF

| # | 最小复现 | gcc/clang | ftlc | 查重结论 | 建议 |
|---|---|---|---|---|---|
| 01 formatter | `std::is_default_constructible_v<std::formatter<NoFmt>>` 等 5 trait | 0 0 0 0 0 | 1 1 1 1 1 | 无重复 | 新 issue（#1263 同族不同症状） |
| 05 basic_format_context | formatter 里 `ctx.locale()` | cc=0 run=0 `x` | cc=1 `no member function named 'locale'` | 无重复 | 新 issue（rejects-valid） |
| 07 basic_format_args | `std::format_args a{};` | cc=1 | cc=0 run=0 | 无重复 | 新 issue |
| 08 basic_format_string | `std::format_string<int> fs("{:s}");` | cc=1 | cc=0 | 同根因 OPEN #995 第 2 项 | 补充到 #995，不新开 |
| 12 vformat | `std::vformat("{18446744073709551616}", ...)` | `rejected` | `accepted [7]` | 同根因 OPEN #1043 | 补充到 #1043（-std=c++20 同样复现） |
| 18 format_kind | `std::format_kind<std::vector<int>>` @ -std=c++20 | cc=1 `not a member of std` | cc=0 `kind=3` | 无本实体 issue；家族 #1365/#1301/#1233 | 新 issue 或并入版本门家族 |
| 20 formattable | `std::formattable<int,char>` @ -std=c++20 | cc=1 `not a member of std` | cc=0 | 同上 | 同上 |

另：17 `enable_nonlocking_formatter_optimization` 为 C++23 实体，-std=c++20 下三方一致拒绝（判「拒绝」）；-std=c++23 下 gcc/clang 有、ftlc 仍缺（note）。

复核命令见各目录 `cmd.txt`；最小复现均为同目录 `repro_min.cpp`。
