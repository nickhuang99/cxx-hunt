# 2026-12-27 — cppreference 新 example 批 2（17 例提交）+ 评审修改

今日（12-27 北京时间 / 2026-12-26 20:07–22:07Z）提交 **17 个新 example** 到 cppreference（均以 Nickhuang99 提交、action=submit 200、API 回读确认），
加上 12-26 晚的 4 个（day/formatter 193056、atomic_notify_one 193059、ranges/greater 193060、bit_and_void 193061），
今天累计 **21 个 revid**（对应 21 个页面）。

## 文件
- `table-21-examples.md` — 操作员要求的三列表：21 条 × (cppreference 页面 / Star Oceans 例子源码 / 自托管 cppreference / 委员会提案)
- `matrix.tsv` — 15 个用例 × 8 编译器（gcc11.4/14.4/15.3/16.2 + clang13/17/22/23）+ clang(16.2-sysroot) + run_gcc16 的退出码矩阵
- `revids-2026-12-27.json` — 17 条提交的 revid/timestamp/user/before-revid/源文件
- `examples/` — 15 个 .cpp 源码（ex13..ex27；ex13–ex26 C++20，ex27 C++26）
- `../2026-12-26/` — 前 12 个例子的源码与报告（ex01..ex12）

## 今日提交清单（17 条，revid 升序）
| # | 页面 | revid | 源文件 |
|---|---|---|---|
| 1 | cpp/atomic/atomic_flag_notify_all | 193063 | ex04_atomic_flag_notify_all.cpp |
| 2 | cpp/utility/functional/copyable_function | 193070 | ex12_copyable_function.cpp |
| 3 | cpp/chrono/weekday_indexed/formatter | 193075 | ex13_weekday_indexed_formatter.cpp |
| 4 | cpp/chrono/year_month_day/formatter | 193076 | ex16_year_month_day_formatter.cpp |
| 5 | cpp/chrono/year_month_day/operator_ltlt | 193077 | ex19_year_month_day_operator_ltlt.cpp |
| 6 | cpp/chrono/weekday_last/operator_ltlt | 193078 | ex20_weekday_last_operator_ltlt.cpp |
| 7 | cpp/chrono/hh_mm_ss/duration | 193079 | ex23_hh_mm_ss_duration.cpp |
| 8 | cpp/chrono/month_day_last/formatter | 193080 | ex14_month_day_last_formatter.cpp |
| 9 | cpp/chrono/month_weekday_last/formatter | 193081 | ex15_month_weekday_last_formatter.cpp |
| 10 | cpp/chrono/year_month_day_last/formatter | 193082 | ex17_year_month_day_last_formatter.cpp |
| 11 | cpp/chrono/year_month_weekday/formatter | 193083 | ex18_year_month_weekday_formatter.cpp |
| 12 | cpp/chrono/month_weekday_last/operator_ltlt | 193084 | ex21_month_weekday_last_operator_ltlt.cpp |
| 13 | cpp/chrono/year_month_weekday/operator_ltlt | 193085 | ex22_year_month_weekday_operator_ltlt.cpp |
| 14 | cpp/chrono/clock_cast | 193086 | ex24_clock_cast.cpp |
| 15 | cpp/chrono/zoned_time/formatter | 193087 | ex26_zoned_time_formatter.cpp |
| 16 | cpp/atomic/atomic/fetch_max | 193089 | ex27_atomic_fetch_max.cpp |
| 17 | cpp/atomic/atomic/fetch_min | 193090 | ex27_atomic_fetch_max.cpp |

（12-26 晚 4 条：day/formatter 193056、atomic_notify_one 193059、ranges/greater 193060、bit_and_void 193061）

## 观察（本轮新踩的坑）
- 源文件里不能出现 `}}`（会提前闭合 {{example}} 模板）。6 个 chrono 例子因 `month_day_last mdl{month{2}};` 这类嵌套花括号触发 ABORT，已改为先 `const month feb{2};` 再套用。
- 提交 URL 用 `https://en.cppreference.com/index.php?<api>` 时偶发 403；改用 `action=query` 读 wikitext 的单个 API 调用也会 403（限流），提交脚本已带 65s 间隔 + skip 已存在。
- cpp/atomic/atomic/fetch_max 是 C++26；gcc16.2 支持 fetch_max/fetch_min（但 store_max 尚未实现）；gcc14/15 和 clang 均不支持。
- Star Oceans 自家 cppreference 镜像：https://www.staroceans.com/cpp/en/cpp/<path>.html（17/17 实测 200）。
- 复核: `https://www.staroceans.com/study/2026-12-27/matrix.tsv`、`revids-2026-12-27.json`、examples/*.cpp 待 S3 上传并 sager scp。
