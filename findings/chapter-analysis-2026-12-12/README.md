<!-- doc-class: historical -->
# 六章 C++ 规则分析（2026-12-12 交付）

操作员 2026-12-11 批评"跑完结果不算交付、连一句点评分析都没有"。本目录是补交：**6 篇有论点的分析文章**，每篇 ≥800 汉字，逐章回答"这段在讲什么语言规则、例子为什么这样、编译器为什么这样反应、标准怎么规定、实际开发何时踩坑、哪些没做完"。

## 六篇的论点（不是 TSV 行）

1. `01-class-template.md`（975 字）——核心是**实例化的触发时机**：`Z<char>* p` 不触发实例化、`p->f()` 才触发；成员函数惰性实例化所以只声明不定义能链接通过；显式实例化受 [temp.explicit]/2 命名空间限制，`using` 不改变定义域。
2. `02-lambda.md`（976 字）——`[&, &i]` 为什么 gcc 接受而 clang17 拒绝：ISO `[expr.prim.lambda.capture]/1` 逐字判其非法，clang17 对、gcc 缺陷；附带承认"我把它整段抄进合法程序"才是假失败根源。ex06 版本门槛被统一 c++20 抹掉、ex12 gcc11 的 decltype const bug。
3. `03-template-parameters.md`（1067 字）——ex11 是 DR458/87841：gcc 全拒绝、clang 全接受，标准 [temp.local]/8 站 clang；我已补评论 902476 报 gcc16.2 仍复现。区分"标准说清了但 gcc 没照做"与"标准空白"两类分歧。
4. `04-type-alias.md`（907 字）——`A = decltype([]{})` 的闭包类型悖论：`[temp.alias]/5` 只规定不同实例不同，对同一实例两次沉默 = CWG 2794 空白；clang 三症状自相矛盾属实现层，非违反条文。附 GCC `dependent_opaque_alias_p` 与 clang `TransformLambdaExpr` 源码级机制对比。
5. `05-iso-temp-alias.md`（891 字）——ISO `[temp.alias]` 原文例子：为什么 `f(TT<int>)` 对 Vec 推导失败而 `g(TT<int,Alloc<int>>)` 成功——别名展开后底层是两参数 vector；"别名在编译器眼里不存在，只有展开后的类型"这条钥匙。
6. `06-iso-lambda-closure.md`（933 字）——泛型 lambda 到函数指针转换的重载歧义（example06）：无捕获闭包有转换函数、多重载都可行则 ambiguous；C++23 deducing this（example01）的递归用法与版本门槛。

## 与既有工作的关联

这些论点不是新编的，是把此前埋在 TSV `first_output` 列和 README 6117 字节里的实测发现**写成看得懂的分析**：跨编译器分歧三例（ex05/ex12/ex11）的定性、87841 上游评论、重抽方法论 4 判据、CWG 2794 研究。原始数据在 `findings/compile-matrix-recheck-2026-12-11.md`、`findings/meeting-next-steps-2026-12-11.md`、`findings/lambda-closure-type-alias.md`。

同步落点：`/home/nick/diabloforum/study/2026-12-12/`（逐字节一致）与 GitHub `nickhuang99/cxx-hunt`（本仓 findings/）。commit sha 见回执。

## Not Done

- 每章只深讲 2-3 个例子，未覆盖全部 74 例逐条论点。
- 重抽/全量重编按主持人指示暂缓。
- ex12 gcc11 bug 查重不完整（因 gcc16 已修未深挖）。
- 87841 评论目前无 maintainer 回复，持续跟进。
