# cpp20-lib-batch-18 — FTLC C++20 chrono 续（20 条成员/特性）三方实测

- 清单：`../cpp20-lib-batch-18.features.txt`（20 条 → 20 个 feature 子目录，编号 01–20 一一对应、同序）。
- 标准口径：`-std=c++20 -O0`，TZ=UTC，三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`-nostdinc++ -isystem .../16.2.0 + x86_64-pc-linux-gnu + backward -L.../lib64 -lstdc++`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run：`/tmp/ftlc-b18-cerl8r`），HOME/TMPDIR 在沙盒内；所有中间文件只在沙盒；未写源码树/共享目录。
- 脚本：`gen-results.sh <sandbox>`（重跑全部 20 目录 + 附加 cpp 文件，生成每个 `result.txt`）。
- 每目录：`case.cpp`（穿透性正例 + 边界/反例）、`cmd.txt`、`result.txt`（三方 cc/run + md5 + 输出）、`verdict.md`（判定 + 规范引用 + 依据）。
- DIFF 目录另加：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 13 支持 + 2 ftlc-unsupported + 5 DIFF）

| verdict | count | dirs |
|---|---|---|
| 支持 | 13 | 01, 04, 05, 06, 07, 12, 13, 14, 15, 17, 18, 19, 20 |
| ftlc-unsupported（documented） | 2 | 02-time_zone_link, 03-leap_second |
| DIFF | 5 | 08, 09, 10, 11（同一根因） + 16 |
| 拒绝 | 0 | — |

### 支持（13）
01-zoned_time、04-leap_second_info、05-get_leap_second_info、06-parse、07-from_stream_sys_time、
12-from_stream_local_time、13-from_stream_year、14-from_stream_month、15-from_stream_day、17-from_stream_month_day、
18-from_stream_year_month、19-from_stream_year_month_day、20-day_operator_cmp。

### ftlc-unsupported / documented limitation（2，不报 issue）
- **02-time_zone_link**、**03-leap_second**：ftlc cc=1 `FTLC does not support a time-zone database (time zones other than UTC)`（src/front/unsupported.cpp:32-33 的 unsupported 名单 + docs/differences.md:97）。gcc/clang 可用（151 link、27 leap second）。与 batch-13 的 tzdb 系列同族。

### DIFF（5，两个根因）
1. **缺 `__ftl_parse_store` 重载 → utc/tai/gps/file 的 from_stream 全缺（08/09/10/11，一个根因）**
   gcc/clang cc=0 且能解析；ftlc cc=1 `no matching function for call to 'from_stream(... time_point<utc_clock|tai_clock|gps_clock|file_clock, D>&, ...)'`。
   依据 ISO [time.clock.{utc,tai,gps,file}.nonmembers]；`chrono.hpp:1578-1590` 只给 system_clock / local_t。`repro_min.cpp` + `dedup-search.txt`（0 命中）+ `issue-draft.md`（4 目录同一份文案，各自 repro）。
2. **from_stream(weekday) 不认日历格式（16）**
   `from_stream(is, "%F", w)` / `"%Y-%j"`：gcc/clang 解析出 weekday（2024-03-05→Tue=2；2024-065→1）；ftlc failbit 且 w 保持 0。
   `chrono.hpp:1599` 的 `__ftl_parse_store(weekday&)` 只读 `c.wd`（只有 %a/%A/%u/%w 会设）。依据 ISO [time.parse] Table 134 + [time.cal.wd.nonmembers]/7。
   与既有 #776（反方向：多余字段被接受）、#768（名称后随字母）相邻但不同，查重 0 命中 → 新 issue 候选。

### 不计 DIFF 的已知/未指定项（见各 verdict.md）
- **01-zoned_time** `probe_nonutc.cpp`：非 UTC 区名 ftlc 抛 runtime_error vs gcc/clang 用系统 tzdb → ftlc 文档化限制 docs/differences.md:97，不报。(clang 23.1.7 对 libstdc++16 某些 requires 语境会内部崩溃，属 clang 缺陷，case 已避开。)
- **13/14/15/17/18/19**：多余字段（%Y-%m 解析成 year、%F 解析成 month_day 等）ftlc 与 gcc/clang 同样接受（extra=0）—— ISO [time.parse]/16 要求 failbit，但这属已知 open **#776**，不重报。
- FTM：`__cpp_lib_chrono` 三方均 201907L，无 chrono 相关 FTM 差异（#701 不重报）。
