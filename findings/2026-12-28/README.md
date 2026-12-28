# 2026-12-28 — 补齐 12-27 缺口 + 新提交 12 例（revid 193174–193182 + 193243–193245）

按 PM 12-28 计划（基于 12-27 回执 3 处缺口）逐条完成。

## ① 12-27 欠的 ≥800 字分析文（已补）
`01-分析-chrono类型安全与format不校验parse校验.md` — **931 汉字 / 7081 字节**（+ .html）。
主题：chrono 值类型（day/month/weekday）三层分工 —— 构造不校验（[time.cal.day.members]/1、/15）、
format 不做语义校验只忠实输出（[time.format] 表 133 + P1361R2 第16段）、parse 校验并置 failbit（[time.cal.day.nonmembers]/8）。
附 GCC 16.2.0 实测：`day{42}.ok()=0`、`format("{:%d}", day{42})="42"` 不抛、`format("{:%a}", weekday{8})` 抛 `format_error`、
`parse "%d" 42` 置 failbit。

## ② 矩阵补到 20 行（已做到 27 行）
`matrix-27.tsv` — 12-26（12 例）+ 12-27（15 例）合并，**27 行** × (8 编译器 + clang(16.2-sysroot) + run_gcc16)，
gcc16.2 列 **27/27 = 0**、run_gcc16 **27/27 = 0**。
`matrix.tsv` — 12-28 新 9 例（ex28–ex36），**9 行**，gcc16.2 **9/9 = 0**、run **9/9 = 0**。

## ③ challenge/403 探测记录（已做）
`02-challenge探测记录.md` — 2026-12-27T11:28:51Z HP IPv6 单读：api_query HTTP 200（1.42s）、page_read HTTP 200（10.68s），
无 403 无 CF 挑战 → **限流已解**，可继续提交。

## ④ 继续提交新 example —— 12 个（revid 193174–193182 + 193243–193245）
| 页面 | revid | 源文件 |
|---|---|---|
| cpp/utility/compare/named_comparison_functions | 193174 | ex28_named_comparison_functions.cpp |
| cpp/utility/compare/partial_ordering | 193175 | ex29_partial_ordering.cpp |
| cpp/iterator/ranges/iter_swap | 193176 | ex30_iter_swap.cpp |
| cpp/numeric/random/linear_congruential_engine | 193177 | ex31_lcg_engine.cpp |
| cpp/utility/compare/weak_order | 193178 | ex32_weak_order.cpp |
| cpp/utility/compare/partial_order | 193179 | ex33_partial_order.cpp |
| cpp/utility/compare/common_comparison_category | 193180 | ex34_common_comparison_category.cpp |
| cpp/numeric/random/mersenne_twister_engine | 193181 | ex35_mersenne_twister.cpp |
| cpp/numeric/random/shuffle_order_engine | 193182 | ex36_shuffle_order_engine.cpp |
全部 action=submit 200 + API 回读确认（revids-2026-12-28.json 9 条）；自托管 cppreference 9/9 实测 200。
`table-12-examples.md` — 三列表（StarOceans 源码 / 自托管 cppreference / 委员会提案）。


## ④b 第二批 3 个（revid 193243–193245，12-28 06:08–06:10 CST / 2026-12-27T22:08–22:10Z）
| 页面 | revid | 源文件 |
|---|---|---|
| cpp/utility/compare/weak_ordering | 193243 | ex37_weak_ordering.cpp |
| cpp/atomic/atomic_ref/fetch_max | 193244 | ex39_atomic_ref_fetch_max.cpp |
| cpp/atomic/atomic_ref/fetch_min | 193245 | ex40_atomic_ref_fetch_min.cpp |
（ex39/ex40 是 C++26：atomic_ref::fetch_max/fetch_min 只有 gcc16.2 支持，gcc14/15 与 clang 全 rc=1 属正常的标准版本门槛。）
另：`table-12-examples.md` 更新为 12 例全表；`matrix.tsv` 更新为 12 行（gcc16.2 12/12=0，run 12/12=0）。

## ⑤ 落盘清单
- README.md / README.html
- 01-分析-chrono类型安全与format不校验parse校验.md / .html
- 02-challenge探测记录.md / .html
- table-12-examples.md / .html（12 例全表）
- matrix-27.tsv（27 行）、matrix.tsv（9 行）
- revids-2026-12-28.json（12 条）
- examples/（ex28..ex36，9 个 .cpp）

## 备注
- ex28–ex30/ex32–ex34 用 C++20；ex31/ex35/ex36 用 C++11（<random> 引擎）。
- 9 个例子 8 编译器全 rc=0（gcc11.4/14.4/15.3/16.2 + clang13/17/22/23）+ clang(16.2-sysroot) 全 0。
- 提案链接年份：P0515R3 → 2017、P0896R4 → 2018（wg21.link 的 Location 现查）；三个 <random> 引擎用 N3337 条文链接（timsong-cpp 200）。

## ⑥ 12-28 反例重写（nick 批评后的补交）
- `04-memory-order-bigint-answers.md` / `.html` + `04-memory-order-bigint-outputs.txt`：memory order 6 问自答（128 位大整数撕裂等 13 个实验，本机 g++ 16.2.0 原始输出）
- `05-compare-family-rewrite.md` / `.html` + `05-compare-runtime-outputs.txt` + `05-compare-compile-errors.txt`：compare 族 6 问与 5 例反例版重写（revid 193257/193259/193260/193261/193262）
- `revids-2026-12-28-counterexample.json`：反例版的 revid 记录
- `bible-notes-2026-12-28.md` 新增「反例法」两节（compare 族 / memory order 逐实验一行结论 + 它防止了什么 + 心得）
- ex39/ex40（atomic_ref fetch_max/fetch_min，原 revid 193244/193245）标记「照本宣科，待重写」
- `06-named-comparison-meaning.md` / `.html` + `06-named-comparison-outputs.txt` + `06-named-comparison-meaning.cpp`：named comparison 存在的意义（P0515R3 §2.1/§2.2.2/§2.5 + [cmp.alg] CPO + ISO646 实测 + 6 实验）- `09-fallback-four-types.cpp` / `09-fallback-four-types-outputs.txt`：fallback 四型实测（Legacy/SixWay/OnlyEq/PartialOnly）
- `10-clause-recon-cmp.md` / `.html`：章节对账 [cmp] 17.12（本地草案 × cppref 镜像 × g++16.2/clang17 实测）
- `examples/three_way_comparable.cpp`：新提交 revid 193324（cpp/utility/compare/three_way_comparable）
- `11-partial-order-deep.md` / `.html` + `partial-order-core/`：partial order 核心（decay/narrow/继承/CPO 约束/排序 NaN 的 UB）+ 7 个实测 .cpp 与输出
- `12-clause-recon-atomics-order.md` / `.html` + `clause-recon-atomics/`：[atomics.order] 32.5.4 章节对账 + relaxed RMW 实测
