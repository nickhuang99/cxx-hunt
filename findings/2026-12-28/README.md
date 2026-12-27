# 2026-12-28 — 补齐 12-27 缺口 + 新提交 4 例

按 PM 12-28 计划（基于 12-27 回执 3 处缺口）逐条完成。

## ① 12-27 欠的 ≥800 字分析文（已补）
`01-分析-chrono类型安全与format不校验parse校验.md` — 931 汉字 / 7081 字节。
主题：chrono 值类型（day/month/weekday）「构造不校验、ok() 自检、format 不做语义校验只忠实输出、parse 校验并置 failbit」三层分工，
引 [time.cal.day.members]/1、/15、[time.cal.day.nonmembers]/8、[time.format] 表 133、P1361R2（2019-07-17）原文，
附 GCC 16.2.0 实测（day{42}.ok()=0、format("{:%d}", day{42})="42" 不抛、format("{:%a}", weekday{8}) 抛 format_error、
parse "%d" 42 置 failbit）。

## ② 矩阵补到 20 行（已做到 27 行）
`matrix-27.tsv` — 12-26（12 例）+ 12-27（15 例）合并，27 行 × (8 编译器 + clang(16.2-sysroot) + run_gcc16)，
gcc16.2 列 27/27 = 0，run_gcc16 27/27 = 0。
另有 `matrix.tsv` — 12-28 新 4 例的矩阵（4 行，全 0）。

## ③ challenge/403 探测记录（已做）
`02-challenge探测记录.md` — 2026-12-27T11:28:51Z IPv6 单读：api_query HTTP 200（1.42s）、page_read HTTP 200（10.68s），无 403 无 CF 挑战 → challenge 已解。

## ④ challenge 已解 → 继续提交 4 个新 example（revid 193174–193177）
| 页面 | revid | 源文件 |
|---|---|---|
| cpp/utility/compare/named_comparison_functions | 193174 | ex28_named_comparison_functions.cpp |
| cpp/utility/compare/partial_ordering | 193175 | ex29_partial_ordering.cpp |
| cpp/iterator/ranges/iter_swap | 193176 | ex30_iter_swap.cpp |
| cpp/numeric/random/linear_congruential_engine | 193177 | ex31_lcg_engine.cpp |
均 action=submit 200 + API 回读确认（revids-2026-12-28.json）。

## ⑤ 落盘清单
- README.md / README.html
- 01-分析-chrono类型安全与format不校验parse校验.md / .html
- 02-challenge探测记录.md / .html
- matrix-27.tsv（27 行）、matrix.tsv（4 行）
- revids-2026-12-28.json（4 条）
- examples/（ex28..ex31，4 个 .cpp）

## 备注
- ex31 用 C++11（linear_congruential_engine 是 C++11），其余 C++20。
- 3 个 compare/iterator 例子用 gcc11.4 也可编（0），ex31 C++11 全 8 编译器 0。
