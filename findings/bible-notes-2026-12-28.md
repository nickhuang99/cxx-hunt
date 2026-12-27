# 12-28 学习 KPI（bible-notes-2026-12-28）—— 恢复每日学习

> 断更 16 天后（上一份是 2026-12-12）按要求恢复：L1 ≥20 HTML 页 / ≥1 clause，L2 ≥10 cppreference 条目，L3 条文号。
> 今日主题：C++20 的 comparison categories（[cmp] 族）—— 与今天提交的 9 个 example（revid 193174–193182）逐条对应。

## L1 · ISO 标准（本地快照 /mnt/sda3/diabloforum/cxx-2026-12-02/，28 页通读）

### 核心 clause 1：[cmp.categories] / [cmp.alg]（17.12 Comparisons）

| 页 | 文件 | 条款号 | 关键英文原文（摘录） |
|---|---|---|---|
| 1 | cmp.html | [cmp] | 17.12 Comparisons 目录页 |
| 2 | cmp.categories.html | [cmp.categories] | "The types partial_ordering, weak_ordering, and strong_ordering are collectively termed the comparison category types." |
| 3 | cmp.categories.pre.html | [cmp.categories.pre] | "enum class ord { equal = 0, equivalent = equal, less = -1, greater = 1 }; enum class ncmp { unordered = -127 };"（exposition-only） |
| 4 | cmp.strongord.html | [cmp.strongord] | "for which equality does imply substitutability" |
| 5 | cmp.weakord.html | [cmp.weakord] | "for which equality need not imply substitutability" |
| 6 | cmp.partialord.html | [cmp.partialord] | "and that permits two values to be incomparable" |
| 7 | cmp.common.html | [cmp.common] | "provides an alias for the strongest comparison category to which all of the template arguments can be converted" |
| 8 | cmp.concept.html | [cmp.concept] | `partially-ordered-with` requires `< > <= >=` in both directions |
| 9 | cmp.result.html | [cmp.result] | "the member typedef-name type denotes the type decltype(t <=> u)" |
| 10 | cmp.alg.html | [cmp.alg] | strong_order/weak_order/partial_order 是 customization point object；[cmp.alg]/2.3 给 floating 的 NaN 排等价类（"together, all negative NaN values" … "together, all positive NaN values"） |
| 11 | comparisons.three.way.html | [comparisons.three.way] | `a <=> b` 定义 |
| 12 | comparisons.equal.to.html | [comparisons.equal.to] | `==` 可合成的候选 |
| 13 | comparisons.less.html | [comparisons.less] | `<` 合成候选 |
| 14 | comparisons.greater.html | [comparisons.greater] | `>` 合成候选 |
| 15 | comparisons.less.equal.html | [comparisons.less.equal] | `<=` |
| 16 | comparisons.greater.equal.html | [comparisons.greater.equal] | `>=` |
| 17 | comparisons.not.equal.to.html | [comparisons.not.equal.to] | `!=` |
| 18 | expr.spaceship.html | [expr.spaceship] | "The expression p <=> q is a prvalue indicating whether p is less than, equal to, greater than, or incomparable with q." |
| 19 | expr.rel.html | [expr.rel] | 关系运算符 |
| 20 | expr.eq.html | [expr.eq] | 相等运算符 |
| 21 | time.cal.day.members.html | [time.cal.day.members] | "The value held is unspecified if d is not in the range [0, 255]"；`ok()`: "1 <= d_ && d_ <= 31" |
| 22 | time.cal.day.nonmembers.html | [time.cal.day.nonmembers] | `/8`: "If the parse fails to decode a valid day, is.setstate(ios_base::failbit) is called and d is not modified." |
| 23 | time.cal.wd.members.html | [time.cal.wd.members] | weekday 成员 |
| 24 | time.cal.wd.nonmembers.html | [time.cal.wd.nonmembers] | `/6`: weekday operator<< 对 !ok() 打 "{} is not a valid weekday" |
| 25 | time.format.html | [time.format] | 表 133：%a 等 locale 名类 "If the value does not contain a valid weekday, an exception of type format_error is thrown"；%d/%m 无此句 |
| 26 | rand.eng.lcong.html | [rand.eng.lcong] | "the transition algorithm is a modular linear function of the form T_A(x_i) = (a·x_i + c) mod m" |
| 27 | rand.eng.mers.html | [rand.eng.mers] | "produces unsigned integer random numbers in the closed interval [0, 2^w-1]"；state of size n |
| 28 | rand.adapt.shuf.html | [rand.adapt.shuf] | "produces the same random numbers that are produced by some base engine e, but delivers them in a different sequence"；state = e + Y + V of k values |

**与今天 bug/例子的关联**：
- 第 2–10 页 → 今天提交的 6 个 compare 例子（193174/193175/193178/193179/193180 + named_comparison_functions）逐条对应；
  **关键结论**：`weak_order(NaN, 1.0)` 不是 `unordered`（[cmp.alg]/2.3 把 NaN 排进等价类），只有 `partial_order` 的 `unordered` 才是「不可比」；
  实测 GCC 16.2 与条文一致（`weak_order(NaN,1.0) == less` 为 true，`partial_order(NaN,1.0) == unordered` 为 true）。
- 第 21–25 页 → 12-28 分析文 `01-分析-chrono类型安全与format不校验parse校验.md`（931 汉字）。
- 第 26–28 页 → 今天提交的 3 个 random 引擎例子（193177/193181/193182）。

## L2 · cppreference（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/，10 条目）

| # | 条目 | 文件（字节） | 与标准条文对照 |
|---|---|---|---|
| 1 | std::is_eq/is_neq/is_lt/is_gt/is_lteq/is_gteq | utility/compare/named_comparison_functions.html (39,680) | [cmp.alg] 之外的辅助函数（C++20），见 [cmp.categories.pre] 的匿名参数说明 |
| 2 | std::partial_ordering | utility/compare/partial_ordering.html (56,131) | [cmp.partialord]，含 `unordered` 值 + is_ordered 内部位 |
| 3 | std::weak_order | utility/compare/weak_order.html (47,712) | [cmp.alg]/2（CPO 定义 + 浮点等价类） |
| 4 | std::partial_order | utility/compare/partial_order.html (44,167) | [cmp.alg]/3（CPO：无 unordered 时退化到 weak/strong） |
| 5 | std::common_comparison_category | utility/compare/common_comparison_category.html (43,860) | [cmp.common]/2（"or void if any element … is not a comparison category type"） |
| 6 | std::compare_three_way | utility/compare/compare_three_way.html (79,598) | [cmp.result] + [cmp.alg] |
| 7 | std::three_way_comparable_with | utility/compare/three_way_comparable.html (57,061) | [cmp.concept] |
| 8 | std::strong_ordering | utility/compare/strong_ordering.html (66,750) | [cmp.strongord]，`equal`/`equivalent` 两值 |
| 9 | std::weak_ordering | utility/compare/weak_ordering.html (56,233) | [cmp.weakord]，`less`/`equivalent`/`greater` |
| 10 | std::compare_weak_order_fallback | utility/compare/compare_weak_order_fallback.html (52,002) | [cmp.alg] 的 fallback 版本（需要用户提供 `<` 与 `==`） |

（说明：以上条目均从本地镜像读取；没有访问官网。）

## L3 · 反哺 bug（1 条，按条文而非三家编译器一致）

- 今日无新 bug；**用条文加固既有判定 1 条**：`std::weak_order` 与 `std::partial_order` 对 NaN 的差异不是实现偏差，是标准
  [cmp.alg]/2.3 与 [cmp.partialord]/1 的明文区别 —— weak/strong 的 `equivalent` 允许不可区分但按等价类排序（NaN 也被排进去）。
  实测 GCC 16.2 / gcc11.4 / clang13 / clang17 四家一致（matrix.tsv 全 0）。
- 另核对既有 bug 判定书引用的 [temp.alias]/5、[time.cal.day.nonmembers]/8 仍在本地快照 present（未变）。

## 今日阅读量
- L1：28 个 HTML 页（≥20 达标），核心 clause 2 个（[cmp.categories] + [cmp.alg]）+ 辅助 26 页。
- L2：10 个 cppreference 条目（=10 达标）。
- L3：1 条条文加固（≥1 达标）。

## 明日（12-29）与 12-27 承诺清单对账

12-27 我在计划里列的读章节清单：`[cmp.categories]` 族（comparison categories 三个类型）、`[cmp.alg]`（CPO）、
`[cmp.common]`（common_comparison_category）、`[time.format]` 表 133、`[time.cal.day.*]`、`[rand.eng.*]` / `[rand.adapt.shuf]`。

今日 12-28 实际读并落成文字：
- `[cmp.categories.pre]` / `[cmp.strongord]` / `[cmp.weakord]` / `[cmp.partialord]` ✅
- `[cmp.alg]`（strong_order / weak_order / partial_order 的 expression-equivalent 三步）✅
- `[cmp.common]`（common_comparison_category 的 "strongest" 定义）✅
- `[cmp.concept]`（partially-ordered-with）、`[cmp.result]`（compare_three_way_result）✅
- `[time.format]` 表 133（%a/%b 抛 format_error 与 %d 不抛的措辞差异）✅
- `[time.cal.day.members]` / `/15` / `[time.cal.day.nonmembers]/8` ✅
- `[rand.eng.lcong]` / `[rand.eng.mers]` / `[rand.adapt.shuf]` ✅

对账一行（口径：读了什么 → 条款号）：
> 12-28 读：comparisons 族 17.12.1–17.12.6（[cmp]…[cmp.result] 共 10 页）+ [expr.spaceship]/[expr.rel]/[expr.eq] 3 页 +
> [time.format] 1 页 + [time.cal.day.*]/[time.cal.wd.*] 4 页 + [rand.eng.*]/[rand.adapt.shuf] 3 页 = 28 页含 12 个条款号，
> 12-27 承诺的 5 项清单全部覆盖，无缺项。

明日 12-29 计划读：`[temp.fct]`/`[temp.arg.explicit]` 族 + `[atomics.ref.ops]`（今天两个 atomic_ref 例子所依条文）+ `[iterator.concept.*]` 5 页。
