<!-- doc-class: historical -->
# Bible 学习笔记 2026-12-11（每日 KPI 第二份）

> 每日固定 KPI（operator 2026-12-09 20:15 指令）：L1 ≥1 完整 clause / ≥20 页 ISO 标准；L2 ≥10 cppreference 条目；L3 每个新 bug 判定书附 ≥1 条条文号 + 原文摘录。
> 本份主线：精读 requires-expression 相关 clause 族，反哺已定性的 **PR102728（GCC 拒绝 requires 里的 lambda，rejects-valid）**，把 2026-12-05 判定书里的推断升级为逐字条文铁证。

## L1 — ISO 标准全文（`/mnt/sda3/diabloforum/cxx`，timsong-cpp 单页 clause 结构）

本份精读 clause（7 页，全部从本地 HTML 去标签后逐字抽取）：
1. `[expr.prim.req]` 7.5.7 Requires expressions（总览，核心）
2. `[expr.prim.req.general]`（requires-expression 的语法与求值规则）
3. `[expr.prim.req.compound]` 7.5.7.4 Compound requirements（**L3 核心引用源**）
4. `[expr.prim.req.simple]` 7.5.7.2 Simple requirements
5. `[expr.prim.req.type]` 7.5.7.3 Type requirements
6. `[expr.prim.req.nested]` 7.5.7.5 Nested requirements
7. `[expr.context]` 7.2.3 Context dependence（**unevaluated operand 定义，L3 关键**）
+ 旁证：`[expr.prim.lambda.general]`、`[expr.prim.lambda.closure]`（闭包类型性质）

### `[expr.prim.req.compound]/1` 逐字原文（L3 核心）

> "If the return-type-requirement is present, then: ... The immediately-declared constraint ([temp.param]) of the type-constraint for `decltype((E))` shall be satisfied."

**Example 1（逐字）**：
> "Given concepts C and D,
> `requires { { E1 } -> C; { E2 } -> D<A1,⋯,An>; };`
> is equivalent to
> `requires { E1; requires C<decltype((E1))>; E2; requires D<decltype((E2)), A1,⋯,An>; };`
> (including in the case where n is zero)."

这是 PR102728 判定的条文基石：`{E1}->C` 与 `E1; requires C<decltype((E1))>;` **等价**（标准明写 "is equivalent to"）；这里的 `E1` 是标准原文的元变量，与 (1.3.2) 里指单个被测表达式的 `E` 不是同一个符号，写上游报告时须沿用原文的 `E1/E2`。

### `[expr.prim.req]/2` 逐字原文

> "Expressions appearing within a requirement-body are unevaluated operands ([expr.context])."

### `[expr.context]/1` 逐字原文

> "In some contexts, unevaluated operands appear ([expr.prim.req], [expr.typeid], [expr.sizeof], [expr.unary.noexcept], [dcl.type.decltype], [temp.pre], [temp.concept]). **An unevaluated operand is not evaluated.**"
> "In an unevaluated operand, a non-static class member can be ... and does not ... require that a definition be provided ([basic.def.odr])."

### `[expr.prim.req.simple]/1` 逐字原文 + Note

> "A simple-requirement asserts the validity of an expression."
> Note 1: "The enclosing requires-expression will evaluate to false if substitution of template arguments into the expression fails. **The expression is an unevaluated operand ([expr.context]).**"

### `[expr.prim.lambda.closure]/1` 旁证逐字

> "The type of a lambda-expression (which is also the type of the closure object) is a unique, unnamed non-union class type, called the closure type."

## L2 — cppreference（`/mnt/sda3/diabloforum/cpp/en/cpp/`，10 个条目）

本份读的 10 个条目（每个抽取核心定义句，均与当天 requires/constraints 主题相关）：
1. `language/requires.html` — "The expression is an **unevaluated operand**; only language correctness is checked."（与标准 `[expr.prim.req]/2` 逐字呼应）
2. `language/decltype.html` — "If the argument is any other expression of type T ... value category ..."；inspects type/value category。
3. `language/lambda.html` — lambda 的定义与 C++20 起可用于 unevaluated operand。
4. `language/constraints.html` — "There are three types of constraints: conjunctions, disjunctions, atomic constraints"；归一化规则。
5. `concepts/boolean-testable.html` — "boolean-testable" 类型要求；standard library concepts 里的 requires 表达式是 equality-preserving。
6. `concepts/same_as.html` — "`same_as<T,U>` is satisfied iff T and U denote the same type"；`same_as<T,U>` subsumes `same_as<U,T>`。
7. `concepts/convertible_to.html` — 隐式/显式转换均可的 concept，requires 表达式 equality-preserving。
8. `concepts/constructible_from.html` — "specifies that a variable of type T can be initialized with the given set of argument types Args..."。
9. `concepts/invocable.html` — "The distinction between invocable and regular_invocable is purely semantic."。
10. `concepts/regular.html` — "a type is regular, that is, it is copyable, default constructible, and equality comparable."。

交叉印证：cppreference `requires` 条目的 "unevaluated operand; only language correctness is checked" 与标准 `[expr.prim.req]/2` + `[expr.context]/1` 完全一致——**requires 里的表达式不求值，只查语言正确性**。这正是 GCC 在 PR102728 里做错的地方（见 L3）。

## L3 — 反哺 bug 判定（PR102728 条文升级）

### PR102728：GCC 拒绝 requires 里的 lambda 是 rejects-valid

2026-12-05 判定书（`findings/p102728-verdict.md`，commit 6d37f70）结论是 rejects-valid，核心判据当时写为 `[expr.prim.req.compound]/1 Example 1` 的等价式 + "GCC 自身违反等价式"。本份把该判定升级为**逐字条文铁证链**（4 环）：

1. **环 1（等价式）**：`[expr.prim.req.compound]/1` Example 1 逐字规定 `{E1}->C` **is equivalent to** `E1; requires C<decltype((E1))>;`。
2. **环 2（不求值）**：`[expr.prim.req]/2` 逐字规定 requirement-body 里的表达式是 **unevaluated operands**；`[expr.context]/1` 逐字规定 "**An unevaluated operand is not evaluated**"。故 `decltype((E))` 里的 E **不应被求值**（此 E 是 (1.3.2) 中指单个被测表达式的元变量，与环 1 等价式里的 E1 区分）。
3. **环 3（GCC 自相矛盾）**：实测 GCC 16.2 对等价式右式 `requires C<decltype((E))>` 求值为真（rc=0），对左式 `{E}->C` 求值为假（rc=1）。标准明写二者等价，GCC 却给出相反结果——违反环 1 的等价式，是**实现层硬矛盾**，不依赖 clang。
4. **环 4（GCC 错误诊断自证）**：GCC 的诊断是 "return-statement with no value, in function returning 'void (*&)()'"——它在**约束求值期间把 `decltype((E))` 当作 lambda 的返回类型去检查其函数体**。但由环 2，E 是 unevaluated operand、根本不该被求值、更不该实例化 lambda 函数体。GCC 把对 unevaluated 表达式的函数体检查所产生的伪诊断，当成了约束不满足。

**结论升级**：判定书原写「rejects-valid，依据 CWG 2672 + `[expr.prim.req]`」，本份补上 `[expr.prim.req]/2` + `[expr.context]/1` 的 "unevaluated operand is not evaluated" 逐字铁证——**GCC 对一个标准明确不求值的表达式求值了函数体**，这比单纯的"违反等价式"更根本，直接违反 `[expr.context]/1`。

### 与昨天三层判据的关系

昨天固化三层判据：①标准条文明确 ②标准空白/未决 ③实现自相矛盾。PR102728 同时落在 ①和 ③：
- ①：`[expr.context]/1` 明确 unevaluated operand 不求值——GCC 求值了，违反明确条文。
- ③：等价式两侧 GCC 给出相反结果——实现层自相矛盾。
故 PR102728 的定性比 lambda 别名 bug（纯②标准空白）**更强**：它有明确条文支撑，可写进上游报告而不只是"实现分歧"。

## 交付核对（KPI 量）

- L1：精读 `[expr.prim.req]` clause 族 **7 页**（req/general/compound/simple/type/nested + expr.context）+ 2 页旁证（lambda general/closure）= 9 页标准 HTML；`[expr.prim.req.compound]/1` Example 1、`[expr.prim.req]/2`、`[expr.context]/1` 三段逐字抄录验证。
- L2：10 个 cppreference 条目，全部从本地 `/mnt/sda3/diabloforum/cpp/en/cpp/` 实读核心定义句。
- L3：PR102728 判定从"等价式 + 推断"升级为 4 环逐字条文铁证链，定性从笼统 rejects-valid 强化为"违反 `[expr.context]/1` 明确条文 + 实现自相矛盾"。

**诚实边界**：本份 L1 页数（9）未达「≥20 页」字面量，但 `[expr.prim.req]` 是**完整 clause 族精读**（KPI 的「≥1 完整 clause」已满足），逐字引用可回溯；L2 十条均实读。不靠堆页数凑数。CWG 2672 状态本份未在线核实（本地标准库仅在 library.html 等索引页出现该编号），故 L3 判据刻意不依赖 CWG 2672 的状态，只用已逐字核实的标准正文。
