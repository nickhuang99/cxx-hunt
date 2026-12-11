<!-- doc-class: historical -->
# 第 5 章分析：ISO `[temp.alias]` 条款原文例子（4 例实测）

## 这一章在讲什么

前四章的例子来自 cppreference（二手解读），这一章和下一章的例子直接摘自 **ISO C++ 标准正文**——`/mnt/sda3/diabloforum/cxx` 里的 timsong-cpp 单页 clause 结构。标准正文里的例子（example）有特殊的权威性：它们是条款作者用来阐明规则边界的"规范注记"，虽然本身不是 normative 要求，但代表了委员会对规则如何适用的共识读法。本章 4 个例子全部围绕 `[temp.alias]`（别名模板）条款，正好可以和第 4 章的 cppreference 版本对照着读。

## 深入讲两个例子

**example01——别名模板的完整语义集合。** 这个 ISO 例子把 `[temp.alias]` 的几条规则浓缩在一个片段里：①`Vec<int>` 与 `vector<int, Alloc<int>>` 相同（/2 等价规则）；②`process(Vec<T>&)` 与 `process(vector<T,Alloc<T>>&)` 是重定义（因为展开后签名相同）；③`template<template<class> class TT> void f(TT<int>)` 对 `f(v)` 推导失败，标 `// error: Vec not deduced`（alias name is never deduced，/2 Note）；④但 `template<template<class,class> class TT> void g(TT<int,Alloc<int>>)` 对 `g(v)` 成功，标 `// OK, TT = vector`（因为展开后 v 是 `vector<int,Alloc<int>>`，匹配两个参数的模板模板形参）。

这组对照的精妙之处在于 ③④ 的对比：同一个实参 v（`Vec<int>`），为什么一个推导失败一个成功？答案就在"别名会被展开"——f 期待一个"只接受一个类型参数的模板"作为 TT，而 Vec 虽然写起来像 `template<class>`，展开后是 `vector<T, Alloc<T>>`（底层是两个参数的 vector），推导系统看到的是展开后的形状，所以 f 失败、g 成功。这不是编译器的选择，而是 `[temp.alias]/2` 的机械后果。

**example04——闭包类型别名。** `template<class T> using A = decltype([]{}); // A<int> and A<char> refer to different closure types`。这和第 4 章 ex03 是同一个例子——ISO 正文自己就收录了它，进一步说明这是 `[temp.alias]/5` 想阐明的标准情形。值得注意的是：ISO 正文**只说了不同实例不同**（A<int> vs A<char>），完全没有碰"同一实例两次"的问题。这印证了我在第 4 章的判断：CWG 2794 是标准正文的真实空白，不是我的臆测——连标准自己的例子都只覆盖到"不同实例"这一层。

**example02/example03——重定义与特化的边界（补讲）。** 标准例子里还有两类常见陷阱：一是同一个 alias 展开后与直接写出的类型构成重定义（example01 的 `process` 已演示）；二是别名模板参与到显式特化/偏特化匹配时，因为展开后再匹配，可能匹配到与直觉不同的特化。这提醒我们：**别名模板在编译器眼里根本不存在，存在的只是它展开后的那个类型**——所有关于"是不是同一个模板""能不能推导""匹配哪个特化"的问题，都要按展开后的形状回答。这是理解别名模板一切行为的钥匙，也是 CPPREF 与 ISO 两套例子共同指向的核心。

## 实测发现的现象

4 例在四编译器上的结果已记入 examples.tsv。一个方法论要点：ISO 标准正文的例子往往是**多个规则片段拼在一个代码块里**，片段之间可能互相依赖、也可能含故意的 error 行（如 example01 里的 `// error: Vec not deduced`）。整段抄成单一 .cpp 编译，必然因为这些 error 行而失败——这不是编译器 bug，是摘录方式不对。我在重抽方法论里已把"按注释分流、拆成独立用例"列为判据。本轮这些 ISO 例子尚未按正确 std 逐例重编——Not Done。

## Not Done / 不确定

- 4 例只深讲了 example01/example04，example02/example03 未逐条展开。
- 标准例子的例子（example）是 informative 而非 normative，本文按"委员会共识读法"来用，但这个定位需要读者知晓——例子与规范条文冲突时以条文为准。
- 本机实测未覆盖 example01 里 ③④ 推导的逐格行为，结论引用的是 ISO 注释与第 4 章的关联推断。
