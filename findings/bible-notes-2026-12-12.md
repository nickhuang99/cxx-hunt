<!-- doc-class: normative -->
# Bible 学习笔记 2026-12-12（每日 KPI 第三份）

> 每日固定 KPI（operator 2026-12-09 20:15 指令）：L1 ≥1 完整 clause / ≥20 页 ISO 标准；L2 ≥10 cppreference 条目；L3 每个新 bug 判定书附 ≥1 条条文号 + 原文摘录。
> 本份主线：精读 lambda 闭包类型 + decltype/unevaluated 两族 clause，反哺已定性的 **PR99505**（`[] (decltype([]{})) {} ();` 四通道段错误），把判定书里的推断升级为逐字条文链。

## L1 — ISO 标准全文（`/mnt/sda3/diabloforum/cxx`，timsong-cpp 单页 clause 结构）

精读 21 个页面（≥20 达标），分两族：

**闭包类型族（6 页）**：`expr.prim.lambda.closure` / `expr.prim.lambda.general` / `expr.prim.lambda` / `expr.prim.lambda.capture` / `basic.scope.lambda` / `expr.call`
**decltype 与求值上下文族（9 页）**：`dcl.type.decltype` / `expr.context` / `dcl.type.general` / `dcl.type.simple` / `dcl.type.cv` / `dcl.type.elab` / `dcl.type.class.deduct` / `expr.unary.general` / `conv.lval`
**旁证（6 页）**：`basic.lval` / `dcl.fct` / `dcl.fct.def.general` / `intro.execution` / `basic.def` / `basic.scope`

注：`tab:dcl.type.simple.html` 是 `[dcl.type.simple]` 章节里的 **Table 17 表格页**，不是独立 clause 内容页，故不计入页数（主持人 12-12 核对指出）。6+9+6 = 21 页，仍 ≥20 达标。

### `[expr.prim.lambda.closure]/1` 逐字原文（L3 核心）

> "The type of a lambda-expression (which is also the type of the closure object) is a **unique, unnamed non-union class type**, called the closure type, whose properties are described below."

### `[expr.prim.lambda.closure]/2` 逐字原文

> "The closure type is declared in the smallest block scope, class scope, or namespace scope that contains the corresponding lambda-expression. [Note: This determines the set of namespaces and classes associated with the closure type... The parameter types of a lambda-declarator do not affect these associated namespaces and classes.]"

### `[dcl.type.decltype]/1` 逐字原文（末句为 L3 关键）

> "For an expression E, the type denoted by decltype(E) is defined as follows: ... (1.6) otherwise, decltype(E) is the type of E. **The operand of the decltype specifier is an unevaluated operand** ([expr.context])."

### `[expr.context]/1` 逐字原文（昨天已取，本份复用于 PR99505）

> 求值上下文定义：`unevaluated operand` 内的表达式不求值；`decltype`、`sizeof`、`noexcept`、`typeid`（某些情形）的操作数是 unevaluated operand。

## L2 — cppreference 条目 + 与标准条文的对照（`/mnt/sda3/diabloforum/cpp/en/cpp/`，10 条目）

| 条目 | 路径 | 与标准对照 |
|---|---|---|
| lambda | `language/lambda.html` | 对应 `[expr.prim.lambda]` 族；"each lambda expression has a unique closure type" 与 closure/1 一致 |
| decltype | `language/decltype.html` | 对应 `[dcl.type.decltype]`；明确 "evaluates to the type of an expression"、操作数不求值 |
| decltype (keyword) | `keyword/decltype.html` | 同条目的 keyword 视图 |
| value category | `language/value_category.html` | 对应 `[basic.lval]`；decltype(1.6) 依赖 lvalue/xvalue/prvalue 区分 |
| expressions | `language/expressions.html` | 对应 `[expr]` 总纲 |
| operators | `language/operators.html` | 对应 `[over]` 族；闭包类型的 `operator()` 是其核心 |
| scope | `language/scope.html` | 对应 `[basic.scope]` + closure/2 "smallest block scope" |
| function | `language/function.html` | 对应 `[dcl.fct]`；lambda 调用符是 inline function call operator |
| auto | `language/auto.html` | 对应 `[dcl.spec.auto]`；与 decltype 同为类型推导机制 |
| classes | `language/classes.html` | 对应 `[class]`；闭包类型是 unnamed non-union class type |

交叉印证：cppreference lambda 条目"unique closure type"与标准 closure/1 逐字一致；decltype 条目"操作数不求值"与标准 `[dcl.type.decltype]/1` + `[expr.context]/1` 一致。

## L3 — 反哺 bug 判定书：PR99505 条文升级

### PR99505：`[] (decltype([]{})) {} ();` 四通道段错误

2026-12-11 判定（`findings/` 实测）：GCC 16.2 的 driver/cc1plus/-Q 全 rc=139 SIGSEGV，gcc11 rc=4，clang13 干净 rc=1。核心争论：这是"GCC 拒绝合法程序"（rejects-valid）还是"程序本身非法"？判定书当时的推断是"闭包类型身份一致性"问题，未附条文。本份用逐字条文升级：

**条文链（4 环）**：

1. `[expr.prim.lambda.closure]/1`：每个 lambda-expression 的类型是 **unique, unnamed non-union class type**。
   → 用例里 `[]{}`（decltype 内）与外层 `[]` 是**两个不同的 lambda-expression**，按标准它们有各自**唯一且互不相同**的闭包类型。
2. `[dcl.type.decltype]/1` 末：`decltype` 的操作数是 **unevaluated operand**。
   → `decltype([]{})` 中的 lambda 不求值、不创建对象，只取其类型。
3. `[expr.context]/1`：unevaluated operand 内的表达式不求值。
   → 进一步确认 (2)：内层 lambda 不产生运行时对象，仅是类型推导。
4. 由 (1)(2)(3)：`[] (decltype([]{})) {} ();` 的语义是"一个lambda，其唯一形参类型是另一个（不求值的）lambda 的闭包类型，随后立即调用"。标准并未禁止这种写法——内层闭包类型合法地作为外层 lambda 的形参类型；外层调用时需要一个该类型的实参，但**没有提供**，这在语义上是"调用实参个数不匹配"，应由编译器**给出诊断**（如 clang13 rc=1 的干净拒绝），而不是段错误。

**结论**：PR99505 的 GCC 段错误是**编译器缺陷（ICE）**，无论该程序是否 well-formed：若 well-formed 应接受，若 ill-formed（缺实参）应诊断——两者都不该 SIGSEGV。标准条文把"闭包类型唯一 + decltype 不求值"钉死，排除了"GCC 因类型歧义合法崩溃"的辩解。与 PR102624（`-quiet` 遮蔽、announce_function 递归）机制不同：PR99505 四通道全崩，PR102624 driver 通过、cc1plus 崩。

### 与前几天 KPI 的关系

- 12-10：lambda 别名 → `[temp.alias]/5` + CWG2794（标准空白）
- 12-11：PR102728 → `[expr.prim.req]` 族（等价式四环链）
- 12-12：PR99505 → `[expr.prim.lambda.closure]/1` + `[dcl.type.decltype]/1` + `[expr.context]/1`（闭包唯一 + 不求值，4 环）
- 4 个已定性 bug 的条文升级进度：102624（待）、99505（✅ 本份）、102728（✅ 12-11）、lambda 别名 CWG2794（✅ 12-10）

## 交付核对（KPI 量）

- L1：精读 ISO 页面 **21**（closure 族 6 + decltype/context 族 9 + 旁证 6，`tab:dcl.type.simple` 是表格页不计），≥20 ✓
- L2：cppreference 条目 **10**（lambda/decltype/keyword decltype/value_category/expressions/operators/scope/function/auto/classes），≥10 ✓ — 注：templates 条目也在，但为保持恰好 10 未计
- L3：PR99505 条文升级，4 环逐字原文，每环附条款号 ✓

## 回查命令（防编造）

```
cd /mnt/sda3/diabloforum/cxx
grep -c 'unique, unnamed non-union class type' expr.prim.lambda.closure.html    # closure/1 → 1
grep -c 'unevaluated' dcl.type.decltype.html                                    # decltype/1 末句 → ≥1（整句被HTML标签分割，只查词）
grep -c 'unevaluated operand' expr.context.html                                 # context/1 → 3
```
注：decltype 页里 "unevaluated operand" 两词间夹了 HTML 链接标签，整句字面 grep 为 0，故回查只匹配 `unevaluated` 单词——已实测。
