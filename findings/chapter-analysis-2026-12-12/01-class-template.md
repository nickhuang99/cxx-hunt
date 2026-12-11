<!-- doc-class: historical -->
# 第 1 章分析：类模板的实例化边界（cppref-class_template，12 例实测）

## 这一章在讲什么

这一章表面是"类模板"，真正的内核是**实例化（instantiation）的触发时机与可见性规则**。C++ 的模板是"按需生成代码"的蓝图：写一个 `template<class T> struct Z`，编译器并不为所有 T 生成代码，只有当代码"用到"某个具体特化时，才把那份蓝图实例化成真实的类或函数。本章 12 个例子围绕三个问题打转：什么时候触发实例化、在哪里允许显式实例化、以及声明了但没定义的成员是否必须实例化。理解这三件事，才能解释为什么有些模板代码链接时报"未定义符号"、有些却相安无事。

## 深入讲两个例子

**ex01——隐式实例化的精确边界。** ISO `[temp.inst]/1` 逐字规定：类模板特化 "is implicitly instantiated when the specialization is referenced in a context that **requires a completely-defined object type** or when the completeness of the class type affects the semantics of the program"。这就是 ex01 全部行为的根源：例子里 `template struct Z<double>;` 是显式实例化整个类；`Z<int> a;` 定义对象，需要一个完整对象类型，触发 `Z<int>` 的隐式实例化；但 `Z<char>* p;` 只是声明一个指针——指针不需要指向类型的完整定义，**不满足 "requires a completely-defined object type"**，所以什么都没实例化。真正的触发点是 `p->f();`：成员访问需要 `Z<char>` 完整，于是此刻才隐式实例化。关键在于，`[temp.inst]/2` 又规定隐式实例化只实例化"声明"（declarations, but not of the definitions, of the non-deleted class member functions...），函数体的定义是更晚、更惰性的步骤——所以 `Z<char>::g()` 只声明未定义，却从未报错，因为 "never needed and never instantiated"。实际开发中，这解释了一个经典困惑：模板类里某个成员函数只声明不定义，只要没人调用它，程序照样链接通过；一旦调用，立刻 undefined reference。

**ex00——显式实例化的可见性限制。** ISO `[temp.explicit]/2` 逐字规定：显式实例化 "may appear in any enclosing namespace of the template"，但必须在模板所属的命名空间（或其外层）中，`using N::Y;` 引入名字并不改变这一点。例子在命名空间 N 里定义 `template<class T> class Y`，然后在全局作用域写 `template class Y<int>;` 被注释掉并标 error——因为全局作用域虽然用 using 引入了 Y，但没有用限定名，编译器按"当前命名空间里的模板"去找会找不到；而 `template class N::Y<char*>;` 用限定名正确指明模板身份、且全局是 N 的 enclosing namespace，因此 OK。反直觉点：`using` 声明影响**名字查找**，但不影响显式实例化所要求的**定义域归属**——两者是不同的机制。CWG DR 的相关讨论也反复确认：显式实例化的位置约束看的是"模板在哪个命名空间定义"，不是"名字在哪里可见"。

## 实测发现的现象

12 例在 gcc-11/16 与 clang-13/17 上的结果此前已记入 examples.tsv。有意思的是这类"语法展示 + 注释里带 error"的例子，整段编译时反而暴露了摘录方法论问题：ex00 里两行标 `// error` 的代码被注释掉了（cppreference 原文就是注释），所以编译通过是应该的；但如果摘录时把注释符号丢掉，就会得到假失败。我在重抽方法论里已把"按 `// OK`/`// Error` 注释分流"列为第一条判据（见 findings/meeting-next-steps-2026-12-11.md）。本轮未对这 12 例逐例做 `-pedantic-errors` 版本门槛重编——Not Done。

**实际开发里什么时候会踩到。** namespace N 里定义模板、外部想显式实例化时，最容易踩 ex00 的坑：直觉上 `using N::Y;` 之后 `template class Y<int>;` 应该可行，实际被 [temp.explicit]/2 拒绝，必须写 `template class N::Y<int>;` 且保证在 enclosing namespace。这类错误在头文件里"看着对、编不过"时很迷惑。而 ex01 的惰性成员实例化则是另一个方向的坑：模板类的成员函数只声明不定义，代码能通过编译和链接（只要没人调用），一旦某处调用就 undefined reference——排查时要找"是不是某个从未实例化的成员函数这次被用到了"。

## Not Done / 不确定

- 12 例的完整逐例分析只深入讲了 ex00/ex01，其余 10 例只做了分类计数，未逐条给出"为什么这样"的论点。
- 显式实例化的 `extern template`（抑制实例化）在此章例子里没覆盖，是这块规则的重要缺口。
- 本机编译器对"未定义成员未实例化"的行为一致，但我没有用链接器（只做了 `-fsyntax-only`），所以"链接期是否真的通过"未实测。
