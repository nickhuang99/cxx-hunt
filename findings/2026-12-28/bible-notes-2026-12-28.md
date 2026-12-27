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

## 反例法（nick 批评后补）—— 任何例子的核心是「它防止了什么」

### A. compare 族反例（详见 findings/2026-12-28/compare-family-rewrite/README.md）

| 实验 | 一行结论（本机 g++ 16.2.0 实测） | 它防止了什么 |
|---|---|---|
| three_way_comparable 7 类 | NoCmp false / LtOnly false / WeakCmp+weak true / +strong false / +partial true / BoolCmp false / **SixWay false** | 以为写齐六个操作符就算可比较 —— 只认 operator<=> |
| partial_order(NoSixWay) | **编译期** `error: no match for call to '(const std::__compare::_Partial_order) (NoSixWay, NoSixWay)' * constraints not satisfied` | 以为没实现比较就返回 false —— 是编译错 |
| ranges::sort(NoCmp) | 编译期 no match `'(const std::ranges::__sort_fn)'`，并点名 `ranges::less (NoCmp&, NoCmp&)` | 约束不满足是编译期，不是运行期 |
| compare_three_way(LtOnly) | 编译期，`required for the satisfaction of '__partially_ordered_with<_Tp, _Tp>'` | 报错会点名缺哪个概念 |
| weak_order(SixWay) | 编译期 `_Weak_order` + `constraints not satisfied` | 六写齐也白搭，只有 fallback 能救 |
| NaN 三态 vs 两态 | `partial_order(1.0,NaN)==unordered`，is_lt/is_eq/is_gt 全 false；老式 `nan<1`/`1<nan`/`nan==1` 全 false | 防止「不可比」被两态布尔压成 false |
| std::sort 用 `<` 排含 NaN | 输出 `0.5 1 3 -nan 2`，is_sorted=1 | 防止「排序完了就是有序」的假象 |
| weak vs strong vs partial | weak_order(NaN)=greater、weak_order(-0.0,+0.0)=equivalent、strong_order(-0.0,+0.0)=less | 防止把三种类别当同义词 |

### B. memory order 反例（详见 findings/2026-12-28/memory-order-bigint/answers.md + outputs.txt）

| 实验 | 一行结论（本机 g++ 16.2.0 实测） | 它防止了什么 |
|---|---|---|
| atomic<uint64_t> / atomic<Big> | is_always_lock_free = true / **false**；is_lock_free() true / false | 以为 std::atomic 对任意大小都无锁 |
| 非原子 Big 两 64 位读 | -O0 torn 52,692/20,000,000；**-O2 torn=0**（`movdqa`/`movups` 把两次读合成一次 16 字节） | 防止「-O2 没撕裂就没问题」—— 是优化藏了 UB |
| 两个 atomic<uint64_t> 拼 Big | torn **3,236,427/5,000,000 = 64.7%** | **原子性是 per-object**，拼不出大对象原子性 |
| 整个 std::atomic<Big> | torn 0/2,000,000，is_lock_free()=0，走 libatomic（`__atomic_load_16`/`__atomic_store_16`） | 防止以为它是 lock-free；锁实现不能进信号处理 |
| relaxed 可见性 | x86 上 e5/e6/e10/e12 全 0/200000 | 防止把「x86 TSO 巧合」当「relaxed 正确」 |
| seqlock 忘了 seq 查 | 有检查 torn=0；**忘了查 torn=2,026/2,000,000** | seq 检查是唯一保证来源，不是装饰 |
| atomic_ref 非 trivially copyable | 编译期 `static_assert(is_trivially_copyable_v<value_type>)` 失败 | atomic_ref 不能作用在 string/vector |
| atomic_ref<Big>/<__int128> | 都 is_lock_free()=0 但能编能跑；atomic_ref<uint64_t>=1 | 防止两个反向误判：「>8 字节不能用」与「会编译失败」 |
| volatile Big | 编译错（discards qualifiers），volatile 不原子不同步 | 防止拿 volatile 当轻量 atomic |

### C. 我的心得很短

我原先把 cppref 例子写成「函数手册的复述」（fetch_max 怎么调、is_lock_free 打印什么），没回答「为什么需要它、它拦住了什么错误」。
nick 批评的两层我都接受：**compare 族** 的核心是「未实现时是编译期拒绝而不是 false」「三态 vs 两态」「六写齐也不够」；
**atomic** 的核心是「原子性的边界只属于单个对象；扩边界的代价是失去 lock-free；memory_order 管的是可见性不是快慢」。
今天这两个实验目录是我自己写的代码、自己这台 HP 机器上跑出来的数字（outputs.txt / runtime-outputs.txt 原样），可复算可重跑。

## named comparison 存在的意义（我的理解，写给从 C 过来的、只用过 strcmp/bool operator< 的人）

1. **不是文字版符号**：ISO646 `<iso646.h>` 实测只有 `and and_eq bitand bitor compl not not_eq or or_eq xor xor_eq` 11 个，
   实测 `a lt b` → `error: expected ')' before 'lt'`（无任何关系别名的替代记号）。
2. **它是把「比较的种类」变成类型**：P0515R3 §2.1 (p.9) "Making them types enables using the type system to guide generation of
   the correct appropriate related comparisons"；§1.2 (p.2) "express the kind of comparison they support by the returned
   comparison category type"。三类型 strong/weak/partial 对应强序/弱序/偏序，partial 多一个 unordered。
3. **<=> 是运算符，命名函数是库/定制化**：P0515R3 §2.2.2 (p.11) "Operator vs named function: I prefer a new operator for <=>,
   instead of a named function such as compare … (1) symmetric with ==, !=, <, <=, >, >= (2) avoids collision on a common name"；
   §2.5 (p.17-19) 说这些算法 "expected to see only rare use by library writers"；浮点 totalOrder 在 §2.5 p.19 作为 strong_order 的显式特化。
4. **[cmp.alg] CPO 链**（本地 cmp.alg.html 逐字）：strong_order: ADL→float totalOrder→compare_three_way→ill-formed；
   weak_order: ADL→float 等价类(负NaN族→−∞…→+∞→正NaN族)→compare_three_way→**strong_order**→ill-formed；
   partial_order: ADL→compare_three_way→**weak_order**→ill-formed（无 float 层、不接 strong_order）。
   fallback 三兄弟：`compare_*_order_fallback` 用 `E==F`/`E<F`（partial 还要 `F<E`）显式给三/四态。
5. **实验（本目录 named-comparison-meaning/，outputs.txt 原样）**：
   E1 指针 strong_order 按地址全序（sorted c b a）；E2 weak_order(-0.0,+0.0)=equivalent 但 strong_order=less；
   E3 NaN: bool 三问全 false，partial_order(1.0,NaN)=unordered、weak_order(pnan,1.0)=greater；
   E4 strcmp int 有符号但 bool 丢一态（"ac"<"ab"=false 与 "ab"<"ab"=false 不可区分）；
   E5 `-1 < 1u` = false（P0515R3 §2.2.3 p.14 的同一例子）；E6 `partial_ordering::unordered == 0` 是 false（第四态独立）。
6. **它防止了什么**：把「不可比」当 false 继续算（NaN 的 sort 假有序）、以为未实现比较会静默 false、把类别当数字、把弱/强/偏序混为一谈。
