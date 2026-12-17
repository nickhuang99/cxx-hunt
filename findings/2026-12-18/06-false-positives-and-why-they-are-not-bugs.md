<!-- doc-class: normative -->
# 12-18 笔记 06：今日查重排除的假阳性一览（写清「为什么不是 bug」同样是产出）

今天跑了很多变体矩阵，rc 出现分歧的格子不下二十处，但**逐条查证后真正能报的为 0**。把每一类排除的理由写
下来，下一次同一现象出现时不必重走一遍，也能避免把「已知缺陷」当「新发现」重复上报。

## 1. 重复 designator：`S s{.a=1, .a=2};`（y02）

- 实测：GCC 11/14/15/16 全 rc=1（`error: '.a' designator used multiple times in the same initializer
  list`）；clang 13/17/22/23 全 rc=0，只发 `-Winitializer-overrides` 警告。
- 排除理由：这是 clang **有意**的 C99 扩展，不是疏漏。llvm-project issue #47037（closed completed，
  Bugzilla 47693 迁移）维护者明写：Clang intentionally accepts the full C99 designated initializer
  syntax in C++ as a longstanding language extension (predating C++20 designated initialization)；
  想要关掉可以用 `-Werror=initializer-overrides`。
- 标准侧：本地草案 [dcl.init.aggr]/5.1 只对**同一匿名 union 成员**规定「There shall be only one such
  designated-initializer-clause」，对普通重复 designator 未见「禁止」字样；[dcl.init.aggr]/4.1.2 要求
  每个 designator 的 subobject set 只含一个子对象，指的是查找歧义而不是重复出现的次数。因此「clang
  接受」至少不是可判定的违规；加上维护者明示系扩展，不进 bug 流程。

## 2. 弱对齐：`alignas(1) int x;`（r12）

- 实测：GCC 11/14/15/16 默认与 `-pedantic-errors` 全 rc=0 接受；clang 4 家全 rc=1 拒绝
  （`requested alignment is less than minimum alignment of 4 for type 'int'`）。
- 标准侧：[dcl.align]/5 逐字「The combined effect of all alignment-specifiers in a declaration
  shall not specify an alignment that is less strict than the alignment that would be required
  for the entity being declared if all alignment-specifiers appertaining to that entity were omitted.」
  并有 [Example 1] 把 `struct alignas(8) S{}; struct alignas(1) U{ S s; };` 标为 error。
- 排除理由：这**是**GCC 已知未修缺陷，但不是新的——Bugzilla **PR65685**「Reducing alignment with
  alignas should be rejected」（status NEW），另有 PR94569「alignas(object) with a weaker (smaller)
  alignment than the alignas(type) of it's type compiles, inconsistent with the C++ standard」
  被标为它的 DUPLICATE。既已在册，不重复报。

## 3. `template<decltype([]{})> struct A{};`（r06）

- 实测：gcc 11.4 / 14.4 → rc=1 `error: lambda-expression in template parameter type`；
  gcc 15.3 / 16.2 与 clang 13/17/22/23 → rc=0 接受。
- 排除理由：查 [temp.param]/11 结构类型要求，与 CWG **2542**「Is a closure type a structural
  type?」（状态 CD7，2023 年 6 月 DR 通过）：标准刚判定闭包类型的结构类型地位（数据成员 public
  与否），因此早先版本按「不接受」处理、新版接受，属于标准澄清后的实现跟进，不是新 bug。
  另一条相关的是 **PR109781**「erroneous error "lambda-expression in template parameter type" for
  tparam lambda returning a lambda」（NEW，14/15/16/17 回归）。与本例属于同族但不同触发点；已
  在笔记 05 单独说明。

## 4. 带 `no_unique_address` 打错位置（w06）、lambda 尾随属性（w28）

- 实测：GCC 4 家只发警告 rc=0；clang 4 家报错 rc=1（`attribute only applies to ...`）。
- 排除理由：[dcl.attr.nouniqueaddr] 与 [dcl.attr.nodiscard] 只规定语义，对「属性写在非法位置」
  的处理，标准并未要求诊断必须是 error（[dcl.attr.grammar] 对 ignorable attributes 允许忽略）；
  GCC 给警告、clang 给错误，两者都在合法范围。个别 GCC 版本上 `-pedantic-errors` 仍 rc=0，说明
  它把这句话当作可忽略属性处理，不是「漏报错误」。

## 5. `[]() requires true { return 0; }`（y23）

- 实测：GCC 4 家 rc=1 `error: constraints on a non-templated function`；clang 13 rc=0（接受），
  clang 17/22/23 rc=1。两边都拒绝，只有 clang 13 一个旧版接受。
- 排除理由：clang 13 是新语法漏检查的旧实现；clang 17 起已收紧。旧版本遗留行为，不是当前缺陷。

## 6. `[x=1, x=2]` 重复 init-capture（y24）

- 实测：GCC 4 家默认只发警告 rc=0，加 `-pedantic-errors` 后 4 家全 rc=1；clang 4 家直接报错 rc=1。
- 排除理由：[expr.prim.lambda.capture]/2 原文「Ignoring appearances in initializers of init-captures,
  an identifier or this shall not appear more than once in a lambda-capture.」——这里两个 `x` 都是
  **init-capture 自己的名字**，不在「ignoring」范围里（原文是「ignoring appearances in initializers
  里对已捕获名字的引用」），故重复应报。GCC 加 pedantic 就报，是诊断分级（警告 vs 错误）的选择，
  不是 accepts-invalid 本身；clang 默认拒。判「是否缺陷」要区别「根本没报」与「报了但级别不同」，
  这条是后者。

## 7. 结论与复算

今日共跑了 15 份 TSV（iso-examples 57×8=456 格、def20 20×8=160 格、cppref 6×8=48 格、diary6 6×8=48、
probe18 10×8、probe19 12×8、hunt18 10×8、hunt19 8×8、hunt20 12×8、hunt21 20×8、v10 10×4、hunt22 30×8、
hunt23 25×8、hunt24 30×8），分歧格子都在上面的清单里得到归因。**今日新 bug = 0 条**（诚实），
不是没跑，是每一格分歧都逐条在 Bugzilla/llvm-project 查到了既有归宿。15 份 TSV 合计 2168 格；所有 TSV 可在
`/home/nick/diabloforum/study/2026-12-18/evidence/` 直接复算：每格是 `-std=... -fsyntax-only <file>`
的退出码，列头对 8 个编译器，编译器路径在 `/home/nick/work/cxx-hunt/tools/compilers.tsv`。
