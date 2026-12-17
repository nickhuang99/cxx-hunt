<!-- doc-class: normative -->
# 12-18 笔记 03：20 个变形例 × 8 编译器（160 格）+ 三处与 ISO 条文的对照

## 一、变形点标注（每条一个「变形点」，全部 20 例 × 8 = 160 格，evidence/def20-matrix.tsv）

| case | 变形点（相对 ISO example） | 结果（GCC4 / clang4） |
|---|---|---|
| d01_alias_lambda_same_inst | 取 [temp.alias] ex4 的 `using A = decltype([]{})` 去掉模板参数 | 8 全 0 |
| d02_alias_template_lambda_two | 回到 [temp.alias]/5 example（`A<int>` vs `A<char>`）加 `is_same` 断言 `!is_same` | 8 全 0 ✅标准 |
| d03_alias_lambda_same_inst_direct | **变形**：`using A = decltype([]{})` 在**同一**别名模板两次实例化（`A<int> x; A<int> y;`） | GCC4=0 / clang4=1（见二）|
| d04_fn_tmpl_spec_lambda | 用 `using L = decltype([]{return 0;})` 显式特化函数模板 `f<L>` | 8 全 0 |
| d05_lambda_alias_fnspec_same | **变形**：把 d04 的 L 换成**模板别名** `template<int N> using LN=...` 再显式特化 | GCC4=0 / clang4=1（CWG 2794 空白）|
| d06_void_t_ex2 | [temp.alias] ex2，应报错 `int has no nested foo` | 8 全 1 ✅ |
| d07_decltype_example1 | [dcl.type.decltype] ex1 补齐 `const int&& foo()` 声明 | 8 全 0 |
| d08_lambda_capture_ex1 | [expr.prim.lambda.capture] ex1（`[&, &i]` 非法 + `[&, i]` 合法混合） | GCC4=0 / clang4=1（GCC 需 -pedantic-errors 才拒）|
| d09_lambda_capture_ex2 | ex2（捕获名与参数同名，应报错） | 8 全 1 ✅ |
| d10_expl_spec_ex2 | [temp.expl.spec] ex2（`template<> class X<int>` 无主模板，应报错） | 8 全 1 ✅ |
| d11_lambda_closure_ex1 | [expr.prim.lambda.closure] ex1 的 glambda 泛型 lambda | 8 全 0 |
| d12_this_auto_fact | 同上 example 的 `this auto self`（C++23 显式对象参数） | c++20: GCC11=1 其他7=0（GCC14/15/16 当 C++23 扩展接受）；c++23: 6/8=0，gcc11+clang13/17=1 |
| d13_lambda_alias_odd | **变形**：`int g(LN<1>)` 与 `g(LN<1>{})` 是否匹配 | GCC4=0 / clang4=1 |
| d14_lambda_alias_same_def | 同一签名两个定义 `int f(LN<1> a){...}` / `int f(LN<1> b){...}` | 8 全 1（gcc 报 redefinition，clang 报 no matching function on call；两者都拒绝）|
| d15_lambda_alias_is_same | `static_assert(is_same_v<LN<1>,LN<1>>)` | GCC4=0 / clang4=1（clang 判不同，assert 失败）|
| d16_lambda_alias_is_same_cross | `static_assert(!is_same_v<LN<1>,LN<2>>)` | 8 全 0（跨实例两边都判不同）|
| d17_expl_spec_lambda | 无主模板的 `template<> void f<L>(L)` | 8 全 1 ✅（[temp.expl.spec]/4）|
| d18_closure_member | 闭包调用 `l()==1` | 8 全 0 |
| d19_uneval_decltype | undevaluated context 里 `decltype([]{})` 参数 | 8 全 0 |
| d19→d20_constexpr_sb | **变形（C++26 P2686R5）**：`constexpr auto [x] = s;` | c++26: gcc11/14/15=1, gcc16=0；clang13/17=1, clang22/23=0 |

（d20 的「clang22/23 rc=0 但 clang13/17 rc=1」= P2686R5 在 22 起 partial 实现；
且 clang22/23 在 `-c`（要 codegen）时报 CGExpr.cpp 断言崩——那是我 12-17 提交的 llvm issue #253589，仍 open。）

## 二、三处与 ISO 条文的对照（逐字引条文，不靠推断）

1. **[temp.alias]/5**（`temp.alias.html` para 5 原文）：
   > "The type of a lambda-expression appearing in an alias template declaration is **different between
   > instantiations** of that template, even when the lambda-expression is not dependent."
   它**只说 between instantiations**；对「同一实例两次出现（`LN<1>` 出现两次是否同一类型）」**没规定**。
   - 实测：d15 `is_same_v<LN<1>,LN<1>>` → GCC 4 家 rc=0（判同）、clang 4 家 rc=1（判异，assert 失败）。
   - 结论：这是标准空白（CWG 2794 open），**不是可提的 compiler bug**，两边读法都能辩护。

2. **[expr.prim.lambda.closure]/1** 原文："The type of a lambda-expression (which is also the type of the
   closure object) is a unique, unnamed non-union class type, called the closure type…"
   → 只说「unique」，没否认可命名（`using L = decltype(...)`）。

3. **[expr.prim.lambda.capture]** ex1 原文含 `[&, &i]{ }; // error: i preceded by & when & is the default`：
   - GCC 4 家在 `-std=c++20` 下 **rc=0 接受**（按警告放过），clang 4 家 rc=1；
   - 加 `-pedantic-errors` 后 GCC 报 `error: explicit by-reference capture of 'i' redundant with
     by-reference capture default` → 证明 GCC 默认 rc=0 是扩展宽容，**不是 accepts-invalid bug**。
   - 这正是操作员 12-17 批评的「-pedantic 门槛」教训：判标准门槛必须加 -pedantic-errors。

## 三、d12 的版本门槛核实

`this auto self`（P0847 deducing this）GCC 声称 GCC14 起、clang 声称 18 起（cxx_status）。
实测：`-std=c++20` 下 GCC14/15/16 rc=0（警告 -Wc++23-extensions），GCC11 rc=1，clang 全 rc=1（13/17 未实现，22/23 要 c++23）；
`-std=c++23` 下 GCC14/15/16 与 clang22/23 rc=0，GCC11 与 clang13/17 rc=1 —— 与官方版本表一致，无矛盾。

## 四、中文论述：这 20 个变形例说明了什么

**变形是从「标准 example」到「能提的 bug」之间唯一的一步。** 直接抄标准 example 只能证明标准对自
己一致；把例子改一处，才有可能碰到两个编译器对同一段代码给出不同结论的格子。这次 20 个变形例里有 7
格出现分歧（d03、d05、d08、d12、d13、d15、d20），逐条判完之后：d08 是 GCC 默认模式的扩展宽容，
加 -pedantic-errors 就拒，不是 bug；d12 是标准版本门槛（this auto 属 C++23，GCC14 起接受、clang 18
起接受），与官方 cxx_status 表一致，不是 bug；d03、d05、d13、d15 指向同一件事——模板别名里的 lambda
闭包类型在「同一实例化」里出现两次时，GCC 判同、clang 判异，而 [temp.alias]/5 只写了
"different between instantiations"，对同一实例沉默，这是标准空白（CWG 2794 至今 open），因此不能当
编译器 bug 提；d20 则是 P2686R5 的 C++26 特性在 clang 22/23 上「语法接受但 codegen 断言崩」——这一条
已经按流程查重后提了 llvm/llvm-project issue #253589（现 open、0 条评论，仍是 0 星，要等维护者确认）。

**为什么必须逐字引条文。** 讨论 d15 时，最容易犯的错误是「GCC 判同所以 clang 错」或者反过来
「标准说 lambda 唯一所以 GCC 错」。这两种说法都会被标准原文打回：[expr.prim.lambda.closure]/1 说的是
"a unique, unnamed non-union class type"——它只排除「有名字、与别的类相同」，并没有禁止你通过
`using L = decltype([]{})` 给它起一个**类型别名的名字**；所以「每个 lambda 是唯一类型」与
「可以给它起别名」二者并不矛盾。真正决定 d15 成败的是 [temp.alias]/5 那一句的作用域：它只规定了
**不同实例化之间**的类型不同，对**同一实例化内两次出现**没规定。标准没规定的地方，两个实现各自选了
一边，就是 CWG 缺陷，而不是 bug。把条文逐字引出来之后，这三句话才能各归各位，不至于把「标准没写」
误当成「gcc 错」。

**变形的边界与诚实。** 本批 20 个变形例里有 13 个 8 家结论完全一致（全 0 或全 1），这些没有 bug
候选，但它们是「本组变形没有撞到坑」的对照，不能只报分歧不报一致；另有 1 条 d14 中 gcc 报
「redefinition」而 clang 报「调用时 no matching function」，虽然都 rc=1，但**诊断给出的位置不同**，
我在表里只写 rc，没有把两者当成同一原因——这条在正文里点出来，避免以后有人拿 rc 相等当「行为一致」。
还有一点要写清：d20 的 clang22/23 在 `-fsyntax-only` 下 rc=0，但加上 `-c` 触发代码生成时会崩
（CGExpr.cpp:3715/3509 的 EmitDeclRefLValue 断言），这是我 12-17 提交的 #253589 的来源；它目前
仍是 open、0 评论，按操作员口径算 0 星，不算成就。
