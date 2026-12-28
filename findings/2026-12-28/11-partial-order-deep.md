# partial order 最核心的问题：异构类型 / decay / narrowing / 继承

nick 的问题（照原文）：「如果两个类型一样，那是不成问题的。但如果类型是所谓的"兼容"，或者涉及类型 decay 或 narrow conversion，
这才是比较 tricky 的地方……① 如果是子类，什么叫做 decay 后的类型？② 从 integer 转化为 float 算 narrow conversion 吗？
③ 子类转父类，或者父类转子类，这些才是最复杂的地方。」+「partial ordering 和 partial order 是什么关系？
它跟 two-way comparison、three-way comparison 之间是什么关系、有什么区别？」
+「它要解决的问题是什么？当初 C++ 引入 partial order 是为了解决什么问题？」

全部本机实测（g++ 16.2.0 -std=c++20；★ 项 clang 17.0.6 逐字相同）。源码在本目录 e1–e6。

## 0. 一句话：partial order 是为了表达「不可比」

C++20 之前比较只有 bool：`nan < 1`、`1 < nan`、`nan == 1` 三个全 false，
**bool 两态把「相等」「小于」「不可比」压成同一个 false**。IEEE 754 的 NaN 让 `a < b` 不是严格弱序：
[alg.sorting]/3-4 要求 Compare 「shall induce a **strict weak ordering**」（irreflexive + comp/equiv 传递），
用 `a < b` 排含 NaN 的数组是**未定义行为（UB）**。
C++20 的 `partial_ordering` 多了第 4 个值 `unordered`（[cmp.categories.pre]/1 `ncmp::unordered = -127`；
[cmp.partialord] 脚注 166 原文："a < b, a == b, and a > b might all be false"）。

实测 `e4_sort_nan.cpp`：`std::sort(v, [](a,b){return a<b;})` 在 `{1.0, NaN, 3.0, 0.5, -2.0, 2.0}` 上得到
```
-2 0.5 1 nan 2 3      is_sorted: 1
```
**`is_sorted` 还是 1（因为 is_sorted 自己也用同一个坏比较），但 NaN 夹在中间** —— 这就是「排完不等于正确」。
`e4b_sort_nan_vs_partial.cpp`：换成 `std::strong_order(a,b) < 0`（IEEE totalOrder）→ `-2 0.5 1 2 3 nan`，
这才是全序（[cmp.alg]/1.3 的 float totalOrder 在 §1.1 的 original P0515R3 p.19 显式特化）。

## 1. 树状关系：partial_ordering（类型） vs partial_order（CPO） vs 两路/三路

| 名字 | 是什么 | 标准位置 | 说明 |
|---|---|---|---|
| `partial_ordering` | **类型**（comparison category type），4 个值 less/equivalent/greater/unordered | [cmp.partialord] 17.12.2.2 | 结果类型 |
| `weak_ordering` | 类型，3 个值，相等不必可替换（substitutability 定义在 [cmp.categories.pre]/4） | [cmp.weakord] | |
| `strong_ordering` | 类型，3 个值，相等必须可替换；「corresponds to total ordering in mathematics」[cmp.categories.pre]/2 | [cmp.strongord] | |
| `partial_order(a,b)` | **CPO**：给 `decltype(a <=> b)` 的类别或从 weak_order 降级而来（[cmp.alg]/3：ADL→compare_three_way→weak_order→ill-formed） | [cmp.alg] 17.12.6 | 名字是动词-名，返回**最弱**合法类型 |
| `weak_order(a,b)` / `strong_order(a,b)` | CPO：更强（strong 还接 IEEE totalOrder；weak 接 float 等价类） | [cmp.alg]/1,2 | |
| two-way comparison | `== != < <= > >=`，**布尔**，编译器按 <=> 重写（[over.match.oper]/3.4.2：relations 的 rewritten candidate 含 reversed `y <=> x`） | [expr.rel]、[over.match.oper] | 两态，无法表达不可比 |
| three-way comparison | `<=>`：一次调用返回一个 category 类型；对算术类型做 usual arithmetic conversions（[expr.spaceship]/4） | [expr.spaceship] 7.6.8 | 三/四态，能表达 unordered |

关系：**`<=>` 是语言运算符，返回 comparison category type；`partial_order`/`weak_order`/`strong_order` 是拿两操作数、
算出该类型序种类的 CPO**。`partial_ordering` 是类型名（名词）：`partial_order` 是函数名（动词）：不同层。
`partial_ordering` 的值可隐式转成 `weak_ordering` 再转 `strong_ordering` 吗？**反向**：
strong → weak → partial 是 IS-A 转换方向（P0515R3 §2.1 p.9 图），所以 partial_order 的结果可以当 weak/strong 用的只有反过来的情况。

## 2. ① decay 后的类型是什么（[expr.spaceship]/1-2 与 [cmp.alg]/1.1）

- `decay_t<const int&>` = `int`；`decay_t<int[3]>` = `int*`（数组→指针 decay）。
  实测 e5：`decay_t<decltype(a)> is int*: true`、`decay_t<const int&> is int: true`。
- **数组名直接 `a <=> b`** 不是合法形式（两边是数组时**不**做 array-to-pointer 转换，[expr.spaceship]/6 Note 1）。
  经 decay 成指针后 `p <=> q` 是 `strong_ordering`，但 **[expr.spaceship]/6.3：对于两指针不等且互不小于时
  "the result is unspecified"** —— 实测 `(p <=> q) < 0` 在 `int a[3], b[3]` 上打印 false 只是某个实现值，**
  不可移植**。同数组内 `p <=> a+2 < 0` = true 才有定义（[expr.spaceship]/6.1-6.2）。
- 先 decay 再比较，也是 [cmp.alg] 全部 CPO 的门槛：**[cmp.alg]/1.1、2.1、3.1、4.1、5.1、6.1
  "If the decayed types of E and F differ … is ill-formed"**（见 §4 的实测）。
- ★ clang17 与 gcc16.2 e5 输出逐字相同。

## 3. ② integer → float 算 narrow conversion 吗（[expr.spaceship]/4）

条文 [expr.spaceship]/4：「If both operands have arithmetic types … the usual arithmetic conversions are applied …
(4.1) **If a narrowing conversion is required, other than from an integral type to a floating-point type, the program is ill-formed.**」
—— **integral → floating 是唯一被允许的 narrowing**；integral→integral 的 narrowing（如 300 → char）是 ill-formed。
所以 `1 <=> 1.0` 合法，结果类型 **partial_ordering**（4.3：both floating → partial_ordering）。
**但「允许」不等于「精确」**：实测 e1/e6（★ clang 同）：
```
decltype(big <=> f) partial_ordering: true
big=16777217, f=16777216.0f:
   big <=> f  == 0   : true   （float 尾数 24 位，16777217 舍入到 16777216）
   big <=> d  == 0   : false  （double 尾数 53 位，能精确表示 16777217；d=16777216.0 → greater）
   big <=> d  = greater ;  (double)big = 1.67772e+07 ; big == d = false
```
即 **int→float 这次转换就把 16777217 变成了 16777216**，所以 `big <=> f` 得 equivalent(0)；
而 int→double 无损失（double 53 位足够），`big <=> d` 得 greater。
**给 nick 的回答**：integral→floating 按 [expr.spaceship]/4.1 **属于被豁免的 narrowing**（合法，但可能丢精度，如 int→float）；
结果类型是 `partial_ordering` 而非 strong——这正是 partial 为「异构算术比较可能不精确/不可比」准备的。
（另：integral→integral 的 narrowing 如 `c <=> 300` 对 unsigned char 是 ill-formed，[expr.spaceship]/4.1；而两路 `c == 300` 只是悄悄转换。）

## 4. ③ 子类 / 父类（最 tricky 的两面）

### 4a. 原生 `<=>` via 派生类：按**静态类型**找 operator<=>，允许 derived→base 转换（一份实现）
实测 e2/e3（gcc16.2 == clang17）：
```
d <=> b well-formed (raw operator)     : true
std::compare_three_way{}(d, b)         : true
three_way_comparable_with<Derived,Base>: true
three_way_comparable<Derived>          : true
Derived{} <=> Derived{} type=strong_ordering: true   （继承 Base::operator<=>）
```
[over.match.oper]/3.1-3.2 的候选集含 Base::operator<=>（经转换）与 reversed 候选 → `d <=> b` 可行。
`three_way_comparable_with<Derived,Base>` 也为 true。
### 4b. **CPO 却全 false**：因为 [cmp.alg] 要 decay 后**类型相同**
```
std::strong_order(d, b)                : false
std::weak_order(d, b)                  : false
std::partial_order(d, b)               : false
compare_weak_order_fallback(d, b)      : false
compare_strong_order_fallback(d, b)    : false
compare_partial_order_fallback(d, b)   : false
（同类型 Base,Base → std::weak_order(b,b): true）
```
—— 这是「两个类兼容了」但 `std::partial_order(d,b)` 编译不过的原因：**CPO 不是运算符，CPO 的门槛是 decay 后同型**。
要在异构上比，用 `<=>`/`compare_three_way`（它们走运算符重写+转换，e3 的 `threeway<Derived,Base>` = true），
不用 `x_order` 这组 CPO。这条是 P0515R3 §2.5 里 CPO 设计为「定制点」的直接后果。

## 5. e. partial_order CPO 对某类型返回什么 —— 「最弱」规则

e1/e3 实测：`std::partial_order(a,b)` 的类型永远是 `std::partial_ordering`（CPO 自己的返回类型），
但它**能不能用**取决于 `decltype(a <=> b)` 能否转成 partial_ordering（[cmp.alg]/3.3 compare_three_way）
或 weak_order 可用（3.4）。所以：
- strong 类型 → partial_order 可用（strong 可转 partial）；weak 类型 → 可用；partial 类型 → 只在 ≤> 返回 partial_ordering 时可用；
- 两类型不同（decay 后）→ **全不可用**（§4b）。
three_way_comparable<T, Cat> 是对称的约束测量（findings 2026-12-28 的 193324 revid：weak 配 strong = false）。

## 6. 对照表（two-way vs three-way vs 命名 CPO 的差别）

| | two-way（==,<,>…） | three-way `<=>` | 命名 CPO（strong/weak/partial_order） |
|---|---|---|---|
| 结果 | `bool`（两态） | comparison category 类型 | comparison category 类型 |
| 不可比 | 说不出来（全 false） | partial_ordering::unordered | 可返回 unordered（仅 partial_order） |
| 实现来源 | 自写 6 个，或由 <=> 重写（[over.match.oper]/3.4.2） | 一个函数 | 只认 ADL 同名 / compare_three_way / 浮点 totalOrder（[cmp.alg]） |
| 默认生成的 | 由 `<=>` 重写 6 个 | — | 无（不是运算符） |
| 异构类型 | 运算符经转换可（[expr.rel]） | 算术做 usual arithmetic conversions（/4）；指针可（/6）；类靠转换 | **必须 decay 后同型**，否则 ill-formed（/1.1 等） |
| 浮点 | `<` 无 NaN 语义 | `partial_ordering`（/4.3） | strong_order 走 IEEE totalOrder（/1.3），weak 走等价类，partial 走 <=> |
| 旧类型（只有 ==/<） | 直接能用 | 不行（无 <=>） | 不行；要显式 `compare_*_order_fallback`（[cmp.alg]/4-6） |

## 7. 原始输出（rc=0，g++ 16.2.0 -std=c++20）

- e1_arithmetic_narrow.cpp：`int <=> double type=partial_ordering: true value=equivalent` /
  `16777217 <=> 16777216.0 = greater  (double)big=1.67772e+07 (big==d)=false` /
  `c <=> 1 type=true value=equal` / `long long <=> double partial_ordering: true` / `nan <=> 1.0f = unordered`
- e2_hierarchy_decay.cpp（★clang同）：见 §4a 的 8 行
- e3_cpo_decay_rule.cpp（★clang逐字同）：见 §4b
- e4_sort_nan.cpp：`-2 0.5 1 nan 2 3   is_sorted: 1`
- e4b：strong_order 排序 → `-2 0.5 1 2 3 nan`
- e5_decay_array.cpp（★clang同）：`decay_t<decltype(a)> is int*: true`、`(p <=> q) < 0 : false`、同数组 true
- e6_fp_vs_double.cpp：`decltype(big<=>f) partial_ordering: true`、`big<=>f==0: true`、`big<=>d==0: false`、`nan<=>1.0f unordered: true`

---

## 8. 补充（16:00 巡检后）：partial_order 页想重写的例子为何不提交

- 16:00 时 API 回读：`cpp/utility/compare/partial_order` 最新 = **193308 Cubbi 2026-12-28T04:55:42Z**（他当天重写了 example：Measurement sensor+value，用 `std::partial_order(a.sensor,b.sensor)` 再比 value）；
  `cpp/utility/compare/partial_ordering` 最新 = **193306 Cubbi 2026-12-28T04:54:37Z**（Reading double + defaulted <=> 静态断言 partial_ordering，打印 less/equivalent/unordered）。
- 这两页都已由管理员在同一日重写成「真的调用该函数 + 体现 unordered」的版本。按 PM 之前对 fetch_max 的裁决先例（不覆盖管理员当日重写），
  **我不提交覆盖**；我的新例子（ex_partial_order_new.cpp：NaN 两路全 false vs unordered、`big<=>f==0` to 1 精度损失、
  `partial_order(int,float)` ill-formed、`d<=>b` 可行但 `partial_order(d,b)` ill-formed）保留在本目录与 study/2026-12-28，
  可作 11 号文档的实测或后续在其实例上补 Notes（先过 PM）。
- 我实际测了一个能补的地方：Cubbi 的 partial_order 例子只比 `sensor`(string) 与 `value`(double)，没有覆盖「异构类型/decay/继承」；
  他的 `std::partial_order(a.value,b.value)` 是同型 double，所以 `partial_order` CPO 的门槛
  （decay 后类型相同，[cmp.alg]/3.1）在页面例子里看不到。这属于 Notes 级的补充，非 example。
