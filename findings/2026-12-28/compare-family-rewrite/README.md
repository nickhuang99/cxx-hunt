# compare 族 6 问与反例重写（ex28/ex29/ex32/ex33/ex34）

编译器 g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++ -std=c++20`，运行 LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64。
原始输出：`runtime-outputs.txt`（5 例跑出来的原样 stdout + exit=0）、`reject/compile-errors.txt`（5 个拒绝对例的报错原文关键句）。

## 6 问自答（全部本机实测）

### 1) named comparison 的核心要求 = partial order 的具体含义？

`std::three_way_comparable` 的实测值（reject/r5）：
```
three_way_comparable<NoCmp>            = false
three_way_comparable<LtOnly>           = false
three_way_comparable<WeakCmp,weak>     = true
three_way_comparable<WeakCmp,strong>   = false
three_way_comparable<WeakCmp,partial>  = true
three_way_comparable<BoolCmp>          = false
three_way_comparable<SixWay>           = false
```
含义：`three_way_comparable<T,Cat>` 要求 `T` 的 `<=>` 能比较、**且**返回的类别能转成 `Cat`。
- 什么都没写（NoCmp）→ false；只写 `<` 和 `==`（LtOnly）→ false；
- `<=>` 返回 `weak_ordering` 的 WeakCmp：与 `weak_ordering` true、与 `strong_ordering` **false**（weak 不能升到 strong）、与 `partial_ordering` true（weak 可转 partial）；
- `<=>` 返回 `bool`（BoolCmp）→ false（bool 不是比较类别）；
- **六个二元操作符写齐（SixWay）仍然 false** —— C++20 的 compare CPO 只认 `operator<=>`，不认老式六个操作符。

### 2) 没实现 partial order 时是**编译期错**还是返回 false？报错什么类型？

**编译期**（约束不满足 / no match），不是运行期 false、不是异常。实测三条（reject/compile-errors.txt）：
```
r1: partial_order(NoSixWay{1}, NoSixWay{2})
  error: no match for call to '(const std::__compare::_Partial_order) (NoSixWay, NoSixWay)'
          * constraints not satisfied
r2: ranges::sort(vector<NoCmp>)
  error: no match for call to '(const std::ranges::__sort_fn) (std::vector<NoCmp>&)'
          * constraints not satisfied
          * error: no match for call to '(std::ranges::less) (NoCmp&, NoCmp&)'
r3: compare_three_way{}(LtOnly{1}, LtOnly{2})
  error: no match for call to '(std::compare_three_way) (LtOnly, LtOnly)'
          * required for the satisfaction of '__partially_ordered_with<_Tp, _Tp>' [with _Tp = LtOnly]
r4: weak_order(SixWay{1}, SixWay{2})
  error: no match for call to '(const std::__compare::_Weak_order) (SixWay, SixWay)'
        * candidate 1: '... requires (__decayed_same_as<_Up, _Tp>) && (__weakly_ordered<_Tp, _Up>) ...'
        * constraints not satisfied
```
也就是说：类型不满足约束时**根本没有候选**（no match for call to ... / constraints not satisfied），
不是静默的 false。而老代码的逃逸口只有显式 `std::compare_weak_order_fallback(a,b)`（只要求 `<` 和 `==`），实测可用。

### 3) 反例：它防止了什么？

**防止「不可比」被两态布尔伪装成 false。** 运行期实测（ex28/ex29/ex32）：
- 老式 `nan < 1` / `1 < nan` / `nan == 1` 全 false（三态压成两态）；
- `std::partial_order(1.0, NaN) == unordered` → true；对 unordered 的 `is_lt/is_eq/is_gt` 三个全 false；
- `std::sort` 用 `a<b` 排含 NaN 的数组：输出 `0.5 1 3 -nan 2`，`is_sorted` 还报 true（自称有序，NaN 夹在中间）；
- `weak_order(pnan,1.0)==greater` true、`weak_order(-0.0,+0.0)==equivalent` true、`strong_order(-0.0,+0.0)==less` true、`strong_order(nnan,nnan)==equivalent` true。

### 4) 报错是什么类型（编译期/运行期）

编译期（上面 4 条全是 `error:` 退出非 0）。运行期只有值（`unordered`/`equivalent` 等枚举），不抛异常。

## 重写的 5 个例子（已提交 cppreference，revid 193257/193259/193260/193261/193262）

| 例子 | 文件 | 提交 revid | 反例点 |
|---|---|---|---|
| ex28 named_comparison_functions | ex28_named_comparison_functions.cpp | 193257 | 注释里给出 NoCmp/SixWay 的编译期被拒（真实 g++ 报错原文）+ 运行期 partial_order(1.0,NaN)==unordered；末尾给 compare_weak_order_fallback(SixWay) 逃生口 |
| ex29 partial_ordering | ex29_partial_ordering.cpp | 193259 | `std::sort` 用 `<` 排含 NaN 数组（is_sorted 假象）+ 四态 less/equiv/greater/unordered + 三谓词全 false |
| ex32 weak_order | ex32_weak_order.cpp | 193260 | weak_order(NaN) 是 greater（不是 unordered）vs partial_order(NaN) unordered；strong vs weak 的 -0.0/+0.0 差别 |
| ex33 partial_order | ex33_partial_order.cpp | 193261 | partial_order 对 SixWay 编译期拒（注释给报错原文）+ fallback 对照 |
| ex34 common_comparison_category | ex34_common_comparison_category.cpp | 193262 | 类别合成 strong+weak=weak、weak+partial=partial、非类别(int) → void（编译期） |

已废除原写法：原 revid 193174/193175/193178/193179/193180（照本宣科版）已被上面 5 个 revid 覆盖（每个页面都是**替换** example 块，
不是另加一段）；原 4 例（+1）的写法作废。
