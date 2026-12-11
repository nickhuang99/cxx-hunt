<!-- doc-class: historical -->
# 第 3 章分析：模板形参与模板实参推导（cppref-template_parameters，32 例实测）

## 这一章在讲什么

这一章 32 个例子是六章里最多的，主题是**模板参数（parameter）与模板实参（argument）之间的映射规则**：类型形参、非类型形参（NTTP）、模板模板形参，以及最微妙的"名字遮蔽"（name hiding）。C++ 模板的复杂性很大程度来自这里——同一个名字在不同作用域可能指不同的东西，而推导（deduction）又会在特定上下文里"放弃推导"。这一章我挑 ex11（名字遮蔽 bug）、ex05（别名模板名不被推导）、以及 NTTP 的版本演进三个点深入讲。

## 深入讲三个例子

**ex11——DR458：成员名遮蔽外层模板参数，但不遮蔽成员自己的模板参数。** 这个例子的代码与 cppreference 原文逐字一致（不是我摘录错），核心是这一段规则：在类模板成员的类外定义中，类模板的成员名会遮蔽外层类模板的模板参数名，**但不会遮蔽成员自身（如果成员是类模板或函数模板）的模板参数名**。例子里 `A` 有个成员类型 `typedef void C` 和成员模板 `template<class U> void g(U)`；类外定义 `template<class B> template<class C> void A<B>::g(C)` 时，函数体里的 `C c;` 应该指**成员模板的参数 C**，而不是 `A` 的 typedef C。实测 gcc-11/16 全部拒绝，报 `error: no declaration matches 'void A<T>::g()'`——gcc 错用了 `A` 的 C；clang-13/17 全部正确接受。**这是真实的、已被上游确认的 gcc bug**：我查重 Bugzilla 命中 87841（NEW，rejects-valid，`[DR458] Member of class template hides template parameter of another member`）和 87842（已 close 的 duplicate）。这条 bug 从 2018 年报出至今 7 年仍 NEW，我在 2026-12-11 补了一条评论报告 gcc 16.2.0 仍复现（评论 id=902476），附最小复现和 clang 对照。实际开发中的影响：如果你在类模板里用了一个成员 typedef 名字，又在成员模板里复用同名模板参数，代码在 clang 上合法、在 gcc 上直接编译失败——这种"编译器分歧"正是跨平台项目的噩梦。

**ex05——别名模板名永远不被推导。** 例子演示 `template<class T> using My_concept = ...` 这类写法在推导中的位置。ISO `[temp.alias]/2` 的 Note 逐字写着 "An alias template name is never deduced"——即编译器在做模板实参推导时，不会去反推 `Vec<T>` 里的 T，因为 `Vec` 只是别名、展开后是 `vector<T, Alloc<T>>`，推导看的是展开后的形式。这解释了一个常见困惑：为什么 `template<template<class> class TT> void f(TT<int>)` 对 `f(v)`（v 是 `Vec<int>`）推导失败——因为 Vec 是别名，TT 无法被绑到"Vec"这个名字上。同理，把 alias 展开后的两个函数模板（`process(Vec<T>&)` 与 `process(vector<T,Alloc<T>>&)`）视为重定义。

**NTTP 的版本演进（ex15/ex19/ex23/ex31）——非类型模板参数在 C++20 大扩张。** C++17 前 NTTP 只能是整型、指针、引用等有限类型；C++20（P1907 等）允许浮点、字面量类类型作为 NTTP。ex15 的 `B<2.5>`（double NTTP）注释标 `error (until C++20)`，ex19 的 `X<&a[2]>`（数组元素地址）也是 `until C++20: error`，ex31 的"NTTP 可以是字面量类类型"明确标 C++20。这些例子再次印证版本门槛的重要性：统一用 c++20 编会让这些"until C++20 报错"的反例全部通过，制造假成功。

**跨编译器对照的实际意义。** 我之所以敢断定这是 gcc bug 而非"标准允许两种读法"，靠的是三重证据：①标准原文 [temp.local]/8 逐字支持 clang 的读法（成员的模板参数不被外层成员名遮蔽）；②cppreference 把这段作为合法例子收录，与 ISO 原文一致；③clang 13/17 两个相隔四年的版本都接受，说明这是 gcc 单方面的实现问题。这和 ex03 的 CWG 2794 标准空白形成鲜明对比——那边是"标准没说清、两种读法都可辩护"，这边是"标准说清了、gcc 没照做"。判别一个跨编译器分歧到底是"标准空白"还是"实现 bug"，靠的就是这种"标准原文 + 多实现 + 上游 issue"的交叉验证。

## 实测发现的现象

32 例里唯一的跨编译器真分歧是 ex11（gcc 全拒绝、clang 全接受），已定性为 DR458 并跟进到上游。其余例子在四编译器上行为一致，或属于"cppreference 语法展示里的故意反例被整段抄入"这类摘录问题（如 ex05 等的 error 行）——不是编译器行为差异。本轮未对 32 例做 `-pedantic-errors` 版本门槛重编，NTTP 那几例的门槛只是从注释推断、未逐格实测——Not Done。

## Not Done / 不确定

- 32 例未逐条写论点，深讲的只有 ex11/ex05 和 NTTP 一组。
- ex11 的 gcc bug 我在 87841 下的评论目前**没有 maintainer 回复**（查 REST 评论数 9，我的 902476 是最后一条），需持续跟进、有人回复要及时回应。
- NTTP 各例的 C++20 门槛未用本机编译器逐格验证。
