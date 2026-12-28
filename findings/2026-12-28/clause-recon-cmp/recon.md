# 章节对账 · [cmp] 17.12 Comparisons（本地草案 cxx-2026-12-02 vs 本地 cppreference 镜像 vs 本机实测）

对账口径：`/mnt/sda3/diabloforum/cxx-2026-12-02/{cmp*.html,compare_*}` 逐条读原文；
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/*.html` 对照 cppref 摘要；
本机 g++ 16.2.0 与 clang 17.0.6 实测（e_three_way_comparable.cpp）。

## 1. 条文逐条

| 条款 | 原文要点（摘录） | cppref 镜像 | 是否有出入 |
|---|---|---|---|
| [cmp.categories.pre]/1 | 三个 category 类型以 exposition-only 成员 `value` 定义；`enum class ord { equal = 0, equivalent = equal, less = -1, greater = 1 }`、`enum class ncmp { unordered = -127 }` | partial_ordering/weak_ordering/strong_ordering 页列出 less/equivalent/greater(/unordered) | 一致（cppref 用枚举值名不写 -127） |
| [cmp.categories.pre]/2 | `strong_ordering` corresponds to the term **total ordering** in mathematics | strong_ordering 页说明 | 一致 |
| [cmp.categories.pre]/4 | substitutability: `f(a)==f(b)` whenever `a==b`，f 只读 public const 的 comparison-salient state | strong vs weak 页说明 | 一致 |
| [cmp.partialord]/1 | partial_ordering permits two values to be **incomparable**；脚注 166: "a < b, a == b, and a > b might all be false" | partial_ordering 页 | 一致 |
| [cmp.weakord]/1 | weak_ordering: equality **need not** imply substitutability | weak_ordering 页 | 一致 |
| [cmp.strongord]/1 | strong_ordering: six two-way operators + equality **does** imply substitutability | strong_ordering 页 | 一致 |
| [cmp.common] | common_comparison_category = strongest category all args convertible to；"stronger" 定义为可转换 | common_comparison_category 页 | 一致 |
| [cmp.concept] `partially-ordered-with` | 8 个谓词都要 well-formed：t<u,t<=u,t>u,t>=u,u<t,u<=t,u>t,u>=t 各 models `boolean-testable`，且 (1.2)-(1.5) 对偶相等 | three_way_comparable 页只写「满足 X」 | cppref 未逐条列，(1.2)-(1.5) 属条文细节 |
| [cmp.concept] `three_way_comparable<T,Cat>` | `weakly-equality-comparable-with<T,T> && partially-ordered-with<T,T> && {a<=>b} -> compares-as<Cat>`，`compares-as` = `same_as<common_comparison_category_t<T,Cat>, Cat>` | 一致 | 一致 |
| [cmp.alg] 6 段 | strong/weak/partial 三个 CPO 顺序链 + 三个 `compare_*_order_fallback`（partial 版要 `E==F,E<F,F<E`） | 五页 compare_*_order_fallback 逐字对 | 一致（cppref 写 "if it is a well-formed expression" 同） |
| [cmp.result] | `compare_three_way_result` 的 type = `decltype(t <=> u)`（unevaluated operand） | compare_three_way_result 页 | 一致 |

## 2. 本机实测（g++16.2 与 clang17 输出逐字相同）

```
SStrong  partial=true weak=true strong=true part_explicit=true
SWeak    partial=true weak=true strong=false part_explicit=true
SPart    partial=true weak=false strong=false part_explicit=true
SBool    partial=false weak=false strong=false part_explicit=false
SInt     partial=false weak=false strong=false part_explicit=false
SStrongNoEq partial=false weak=false strong=false part_explicit=false
```

对照条文的关键结论（每条都被实测证实）：
1. `three_way_comparable<T, strong_ordering>` 对 `weak_ordering` 类型是 **false**（compares-as 不同 → 这就是「weak 不能冒充 strong」）；
2. `three_way_comparable<T, weak_ordering>` 对 `partial_ordering` 类型是 **false**（partial 也不能当 weak）；只有 `partial` 列全 true（默认 Cat = partial_ordering，见 [cmp.concept] 声明默认参数）；
3. 只有 `<=>` 返回 **bool** 或 **int** 全都 false（`bool` 不是 category 类型；`int` 不 convertible to ordering）→ 即 [cmp.alg] 的 `compare_three_way` / op 约束把它们排除；
4. **只写 `<=>` 不写 `==`** 也 false（`weakly-equality-comparable-with` 要求 `==`/`!=` 都在）—— 这是 SStrongNoEq 那行。

## 3. 对账结论

- 条文（本地 2026-12-02 草案）与 cppreference 本地镜像（2025-02-09）在 [cmp] 17.12 家族上**无实质出入**；
  唯一值得记的差异是 cppref 对 `partially-ordered-with` 只写概念名，不列 8 谓词与 (1.2)-(1.5) 的等式约束。
- 实测证实「Cat 参数不是提示、是**约束**」（不满足 compares-as 就 concept 为 false）。
- 本对账覆盖：条款 10 条（L1: 精读 cmp.categories/cmp.concept/cmp.alg/cmp.result 4 组条文 + 6 个 cppref 页 = 10 页）；
  L2: 5 个 cppref 页（compare_partial/strong/weak_order_fallback、common_comparison_category、strong_ordering）+ 1 个概念页；
  L3: 6 行 concept 矩阵对拍条文三处判据。
