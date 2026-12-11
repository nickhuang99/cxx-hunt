<!-- doc-class: historical -->
# 第 2 章分析：Lambda 捕获与闭包类型（cppref-lambda，21 例实测）

## 这一章在讲什么

Lambda 是 C++11 引入、此后每版标准都在充实的特性。这一章 21 个例子覆盖了 lambda 的两条主线：**捕获列表的语法规则**（谁被捕获、按值还是按引用、`this` 怎么处理）和**闭包类型的性质**（lambda 表达式产生什么类型、它能转换成什么）。前者是初学 lambda 最容易踩坑的地方，后者是理解泛型 lambda、lambda 转函数指针等高级用法的关键。我把这一章分成"捕获语法"、"版本门槛"、"闭包类型转换"三条线来讲。

## 深入讲三个例子

**ex05——`[&, &i]` 为什么 gcc 接受、clang17 拒绝。** 这个例子是我在跨编译器矩阵里发现的真分歧。代码第 6 行 `[&, &i] {}`：捕获默认已经是 `&`（按引用捕获一切），却又显式写 `&i`（按引用捕获 i）。ISO `[expr.prim.lambda.capture]/1` 的标准原文逐字写着：`[&, &i] {}; // error: i preceded by & when & is the default`——因为 `&` 默认已经覆盖 i，再写一次 `&i` 是 ill-formed。所以 **clang17 报 error 是对的，gcc 接受是缺陷**。实测：g++-11/16 全部 rc=0（只报一条 warning "explicit by-reference capture of 'i' redundant"），clang++-17 rc=1 正确拒绝。有意思的是 clang-13 也漏诊（只报 `-Wunused-value`），说明 clang 是在 13→17 之间才补上这条诊断。实际影响很实在：写 `[&, &i]` 的代码在 gcc 上能编过、换 clang17 就失败，跨平台项目会踩坑。**更重要的是我最初把这个例子的 FAIL 归为"编译器 bug"是错的**——它其实是 cppreference 语法展示里带 `// Error` 注释的故意反例，我整段抄进合法程序才是假失败的根源（详见 findings/compile-matrix-recheck-2026-12-11.md）。

**ex06——版本门槛被统一 `-std=c++20` 抹掉。** 这个例子同时含 `[=, *this]`（C++17 起合法）和 `[=, this]`（C++20 起合法）。我用 `-std=$S -pedantic-errors` 重编，门槛清晰显现：c++11/14/17 全部 rc=1（拒绝）、c++20 rc=0。而不加 `-pedantic-errors` 时，gcc 把版本外特性当扩展接受——c++11 下 `[=,*this]` 只报 `-Wc++17-extensions` warning，rc=0。这揭示了一个方法论要点：**判断"某特性从哪个标准起合法"，必须加 `-pedantic-errors`，否则编译器的扩展接受行为会把门槛掩盖**。我原来统一用 `-std=c++20` 编所有例子，等于把所有版本差异焊死了，这正是操作员批评的致命处。

**ex12——gcc-11 的 `decltype((r))` const 推导 bug。** 例子里 `decltype((r)) r2 = y2;`，cppreference 注释明说 `r2 has type float const&`（因为 lambda 非 mutable 且 r 是左值），y2 同为 `float const&`，赋值理应合法。实测 gcc-11 报 `error: binding reference of type 'float&' to 'const float' discards qualifiers`——它把 lambda 内未捕获变量的 `decltype((r))` 推导成了 `float&`，漏掉了 const。gcc-16 和两版 clang 都正确推导为 `const float&` 并接受。这是**已被新版修复的真实编译器 bug**，不需要新提 bug（我查重过，标题措辞没命中，但因 gcc16 已修未深挖，列为 Not Done）。

## 实测发现的现象汇总

21 例里，按复合键（chapter+example_id）重算有 3 条真分歧，其中 2 条在本章（ex05、ex12），第 3 条在 template_parameters 章。ex05 是"摘录反例 + clang13 漏诊"，ex12 是"gcc11 已修 bug"。其余例子在四编译器上一致。一个反复踩的坑：clang 用 `-isystem /usr/include/c++/11` 后仍可能在链接阶段找不到 libstdc++ 而 rc=1，必须用 `-fsyntax-only` 才是真实的语法判定——这个假阴性我这轮踩了第 4 次。

**实际开发里什么时候会踩到。** 捕获默认是新手与老手都会翻车的地方：`[&, i]` 表示"其余按引用、唯独 i 按值"，在 lambda 生存期长于局部变量时，这是避免悬空引用的关键手法；而 `[=, &i]` 相反——"其余按值、唯独 i 按引用"，如果 i 是局部且 lambda 被异步执行，就是悬空引用 bug。理解"默认 + 例外"的语义，直接决定并发代码的安全。`this` 的处理更微妙：C++17 前捕获成员要写 `[=, *this]`（拷贝整个对象），C++20 起 `[=, this]` 按引用捕获 this 指针——两者生命周期完全不同，混用会导致对象销毁后 lambda 访问悬空指针。这些差异在 ex05/ex06/ex07 里都有对应的语法形态。

## Not Done / 不确定

- 21 例未逐条写出"为什么这样"的论点，只深讲了 ex05/ex06/ex12 三条最有争议的例子。
- ex12 的 gcc11 bug 查重不完整（两种标题措辞 REST 均为 0 命中，可能 bug 标题用了别的措辞），因 gcc16 已修未继续深挖。
- clang13→17 之间具体哪个版本补上 `[&, &i]` 诊断未二分（本机只有 13 和 17 两个 clang 版本可直接测）。
