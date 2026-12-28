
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
