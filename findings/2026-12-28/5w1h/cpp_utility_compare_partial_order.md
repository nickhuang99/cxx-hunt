# 5W1H 报告：cpp/utility/compare/partial_order（revid 193179 / 193261）

- example 源码：`study/2026-12-28/examples/ex33_partial_order.cpp`（2172 B）
- 页：https://en.cppreference.com/w/cpp/utility/compare/partial_order
- 注：revid 193261 是 12-28 06:5x CST 的「反例版重写」（替换 193179）。**12-28 04:55Z Cubbi 又重写成 193308**（Measurement{sensor,value} 双字段 partial_order + NaN unordered）。
  本报告的 example 指**我提交的 193261 版**；Cubbi 版未覆盖。

## 1. Why —— 委员会为什么引入它

- 标准正文 [cmp.alg]/3（本地 cxx-2026-12-02/cmp.alg.html）逐字：
  `partial_order(E,F)` 是 CPO；(3.1) decayed 类型不同 → ill-formed；(3.2) ADL 找到的 `partial_order`；
  (3.3) `partial_ordering(compare_three_way()(E,F))` 若 well-formed；(3.4) 否则若 `weak_order(E,F)` well-formed；(3.5) 否则 ill-formed。
- 动机（P0515R3 §2.1 p.9）："Making them types enables using the type system to guide generation of the correct
  appropriate related comparisons"；§1.4 p.2：partial_ordering "additionally permits unordered results"。
  **引入 partial 的根因**：IEEE 754 的 NaN 使 `a<b`、`a==b`、`a>b` 可以同时为 false（[cmp.partialord] 脚注 166 原文：
  "That is, a < b, a == b, and a > b might all be false."）—— 两态 bool 说不出「不可比」。
- 反例（实测）：`std::sort(v, [](a,b){return a<b;})` 对含 NaN 的 vector 是 UB（[alg.sorting]/3-4 Compare 须 strict weak ordering）；
  实测输出 `-2 0.5 1 nan 2 3` 且 `is_sorted=1`（NaN 夹在中间而 is_sorted 仍报 1）；换 `std::strong_order(a,b)<0` 才 `-2 0.5 1 2 3 nan`。
- 另一个「没有它」的反例（这就是 example 里的）：老式六操作符类型 `SixWay`（无 `<=>`）
  调 `std::partial_order(SixWay{1},SixWay{2})` → 编译期 `error: no match for call to '(const std::__compare::_Partial_order) (SixWay, SixWay)' / constraints not satisfied`。

## 2. What —— 它到底是什么

- `std::partial_order`：customization point object，**对象**而非模板函数（[cmp.alg]/3 开头 "denotes a customization point object"）。
  返回类型恒为 `std::partial_ordering`（四值 less/equivalent/greater/unordered）。
- 门槛是「decayed 类型相同」（/3.1）。所以 `partial_order(int,float)`、`partial_order(Derived,Base)`
  都是 **ill-formed**（实测 e3：`partial_order(d,b) well-formed false`），尽管 `d<=>b` 合法。
- 与 weak_order/strong_order 的链：partial_order 走 compare_three_way 或 weak_order；weak_order 走 compare_three_way 或 strong_order；
  strong_order 走 ADL 或浮点 totalOrder（[cmp.alg]/1.3）。**partial 是最弱**（[cmp.categories] 的 IS-A 转换方向 strong→weak→partial）。
- fallback 三兄弟（[cmp.alg]/4-6）是**显式**名字：只有 `compare_partial_order_fallback` 能返回 unordered（要 E==F、E<F、F<E 三个都 well-formed）。

## 3. Where —— 在哪里用

- 头文件 `<compare>`，C++20。
- 用在：想统一拿到 `partial_ordering` 结果的地方——比如写 `struct Measurement{string sensor; double value;}` 的复合比较（Cubbi 193308 的用法），
  或调用泛型代码只接受 partial_ordering。
- 边界：只想比 float 用 `<=>`（[expr.spaceship]/4.3 直接给 partial_ordering）就够；
  要「强全序按地址」对指针用 `strong_order`（[cmp.alg]/1.4 compare_three_way→strong）；两类型不同**不能用 CPO**。

## 4. When —— 什么时候用 / 不要用

- 正例：`std::partial_order(1.0, nan)` == unordered；复合类型把多个字段的 `<=>` 类别统一成 partial_ordering 再比较。
- 反例 1（不要用）：两类型不同（int vs float，Derived vs Base）→ `partial_order` **编译不过**（要用 `<=>` 或 `compare_three_way`）。
- 反例 2（不要用）：老式六操作符类型（没有 `<=>`）→ `partial_order` 编译不过，要用 `compare_weak_order_fallback`（ex33 实测：它给 less）。
- 反例 3（不要用）：拿它当强序用 —— partial 可能给 unordered，用它决定严格序的算法会错。

## 5. Who —— 谁是读者

- 写过 C++17 六操作符类型、C++20 换成 `<=>` 的人；以及以为「没实现比较会返回 false」的人（本 example 的 SixWay 直接把这个破除）。
- 看完带走：CPO 只认 `<=>`/ADL；错误是**编译期**约束不满足，不是 false；老式类型有**显式** fallback 桥。

## 6. How —— example 怎么说明观点

- ex33 结构（四段，对应上面四问）：
  - 注释 1（SixWay 定义后）→ What 的反例：有六个操作符但没 `<=>`；
  - 大段注释：GCC 16.2 的实际报错原文（`no match for call to ... constraints not satisfied`）→ 编译期而非 false；
  - main 第 1-2 行：`partial_order(1.0,2.0)==less`、`partial_order(1.0,NaN)==unordered` → partial 的语义；
  - main 第 3 行：`compare_weak_order_fallback(SixWay{1},SixWay{2})==less` → 显式的桥。
- 实测（g++16.2 -std=c++20 -O1 ex33_partial_order.cpp）：
```
partial_order(1.0, 2.0) == less      : true
partial_order(1.0, NaN) == unordered : true
compare_weak_order_fallback(SixWay{1}, SixWay{2}) == less : true
```
- **弱点（诚实）**：ex33 里**没法真的让编译失败**（失败的代码是注释）；「decay 后类型不同 → ill-formed」这一层没进 example（在 11 号文档里）。
- 诚实边界：只跑 g++16.2；clang 未跑这份；没覆盖 193308 Cubbi 版。

## checkpoint

- 引用都来自本地草案 [cmp.alg]、[cmp.categories]、[cmp.partialord] 与 P0515R3 p.2/p.9；**未**核 P0768R1/P1614R2 的 Motivation（它们把 [cmp.alg] 写成 CPO，本次只引条文）。
- ex33 的「编译期反例是注释」这一弱点：由 PM 判是否要求改 example。
