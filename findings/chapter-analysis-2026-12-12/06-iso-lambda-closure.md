<!-- doc-class: historical -->
# 第 6 章分析：ISO `[expr.prim.lambda.closure]` 条款原文例子（9 例实测）

## 这一章在讲什么

这一章 9 个例子摘自 ISO 标准的 `[expr.prim.lambda.closure]`（闭包类型）条款，讲的是**lambda 表达式产生的闭包类型究竟是什么、能干什么**。核心命题在 /1：闭包类型是"unique, unnamed non-union class type"——唯一、无名、非联合的类类型。围绕这个类型，标准规定了：泛型 lambda 的调用运算符是模板、闭包类型如何转换到函数指针、捕获如何改变转换合法性、以及 C++23 新增的显式对象形参（deducing this）。本章挑 example01（泛型 lambda + 显式对象形参）和 example06（闭包到函数指针转换的歧义）深入讲。

## 深入讲两个例子

**example01——泛型 lambda 的表达力与 C++23 deducing this。** 这个例子信息密度极高：①`typename glambda = [](auto a, auto&& b){ return a<b; }` 是泛型 lambda，调用运算符是模板，所以 `glambda(3, 3.14)` 合法；②`vglambda` 返回一个嵌套 lambda，演示按值捕获参数包 `ts` 并跨层传递（`[=]` 捕获 + `std::forward`），这是泛型 lambda 做高阶函数的典型用法；③`fact = [](this auto self, int n) -> int { return n<=1 ? 1 : n*self(n-1); }` 是 **C++23 的显式对象形参**（P0847 deducing this）——lambda 显式接受"自己"作为第一个参数，从而无需捕获自身就能递归。这在 C++23 之前要靠 `std::function` 或 Y-combinator 式的丑陋写法。版本门槛在这里非常重要：`this auto self` 只有 C++23 起合法，用旧标准编会失败——又一次印证逐例标 std 的必要性。

**example06——闭包类型到函数指针的转换与重载歧义。** 这个例子的规则根源是 ISO `[expr.prim.lambda.closure]/7` 逐字规定：闭包类型 "with no lambda-capture ... has a conversion function to pointer to function with C++ language linkage having the same parameter and return types as the closure type's function call operator"，而且 "The conversion is to 'pointer to noexcept function' if the function call operator is noexcept"。要点有三：①**只有无捕获的闭包才有这个转换函数**——一旦捕获了变量，函数指针无法携带捕获状态，转换就不存在；②泛型 lambda 的调用运算符是模板，转换函数也随之能生成多个不同签名；③转换是"用户定义转换"，在重载决议中优先级低于精确匹配。例子定义 `f1(int(*)(int))`、`f2(char(*)(int))`、`g(int(*)(int))`/`g(char(*)(char))`、`h(int(*)(int))`/`h(char(*)(int))`，用泛型 lambda `glambda = [](auto a){ return a; }`。标准注释给出的结论：
- `f1(glambda)` OK——闭包转换到 `int(*)(int)`，唯一匹配。
- `f2(glambda)` error——`char(*)(int)` 不可转换（lambda 参数 auto 推导为 int，返回 int，与 char 返回类型不匹配）。
- `g(glambda)` ambiguous——两个重载都能通过闭包转换到达，编译器无法抉择。
- `h(glambda)` OK，调用 #3——因为 `char(*)(int)` 那条需要额外转换路径，而 `int(*)(int)` 是精确匹配。

为什么"闭包到函数指针"会导致歧义？因为泛型 lambda 的转换函数模板可以生成多个不同的函数指针签名，当两个重载都"可行"时就没有唯一最佳匹配。实际开发中，把泛型 lambda 传给重载函数集合时遇到 ambiguous，根源往往就在这里——解决方法通常是显式指定 lambda 的参数类型（放弃泛型）或用静态转换固定签名。

## 实测发现的现象

9 例在四编译器上的结果已记入 examples.tsv。这批 ISO 例子同样存在"多个片段拼一块、含 error 行"的问题（example06 里 `// error: ID is not convertible`、`// error: ambiguous` 等），整段编译必失败，属摘录方式问题而非编译器 bug。真正在跨编译器上有价值的发现来自前几章（ex05/ex11/ex12），本章例子主要用于理解闭包类型的标准语义。本轮未对 9 例按正确 std（尤其 C++23 那例）逐格重编——Not Done。

**其余例子速览（补讲）。** example02-05 主要演示捕获对闭包转换的影响：ISO `[expr.prim.lambda.closure]/7` 的转换函数要求 "no lambda-capture"——一旦捕获任何变量，闭包就不可能转换成普通函数指针，因为函数指针无法携带捕获的状态。这是"lambda 能当回调传给 C API"的前提条件，也是很多人遇到 `cannot convert lambda to function pointer` 的根因。example07-09 则覆盖泛型 lambda 调用运算符的模板性质与闭包类型属性——`[expr.prim.lambda.closure]/3` 逐字规定闭包类型 "is not an aggregate type and not a structural type"，这直接影响它能否作 NTTP、能否聚合初始化。理解"捕获状态 → 无转换函数 → 不能当 C 回调"这条链，是把 lambda 用于事件注册、信号处理等场景的基础。

## Not Done / 不确定

- 9 例只深讲了 example01/example06，其余 7 例未逐条展开。
- example01 的 C++23 `deducing this` 门槛未用本机 clang23/gcc16 逐格验证。
- 闭包到函数指针转换的重载决议，本文引用的是标准注释与 cppreference 的既定结论，未在本机逐例重跑确认四编译器一致。
