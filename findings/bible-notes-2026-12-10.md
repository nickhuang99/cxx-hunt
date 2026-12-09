<!-- doc-class: historical -->
# Bible 学习笔记 2026-12-10（每日 KPI 第一份）

> 每日固定 KPI（operator 2026-12-09 20:15 指令）：L1 ≥1 完整 clause / ≥20 页 ISO 标准；L2 ≥10 cppreference 条目；L3 每个新 bug 判定书附 ≥1 条条文号 + 原文摘录。
> 本份主线：从「更新」入手学 `[temp.alias]`（CWG 2794 争议条款），反哺已定性的 lambda 闭包类型别名 bug。

## L1 — ISO 标准全文（`/mnt/sda3/diabloforum/cxx`，timsong-cpp 单页 clause 结构）

本份精读 clause：
1. `[temp.alias]` 13.7.8（全文 5 段，14960 B 的 HTML）
2. `[temp.expl.spec]` 13.7.6（旁证：显式特化的可达性要求）
3. `[expr.prim.lambda.closure]`（旁证：闭包类型的唯一性定义）
4. `[dcl.pre]` `[temp.arg]` `[temp.param]`（辅助：alias-declaration / 模板实参形式）

### `[temp.alias]` 逐字原文（本次学习核心，L3 引用源）

- **/1**："A template-declaration in which the declaration is an alias-declaration declares the identifier to be an alias template. An alias template is a name for a family of types."
- **/2**："When a template-id refers to the specialization of an alias template, it is equivalent to the associated type obtained by substitution of its template-arguments for the template-parameters in the defining-type-id of the alias template." + Note: "An alias template name is never deduced."
- **/3**："However, if the template-id is dependent, subsequent template argument substitution still applies to the template-id."
- **/4**："The defining-type-id in an alias template declaration shall not refer to the alias template being declared. The type produced by an alias template specialization shall not directly or indirectly make use of that specialization."
- **/5**（争议核心，逐字）："**The type of a lambda-expression appearing in an alias template declaration is different between instantiations of that template, even when the lambda-expression is not dependent.**" 例：`template <class T> using A = decltype([] { }); // A<int> and A<char> refer to different closure types`

### 关键洞察：条文对「同一实例」沉默

`/5` 只规定 **different between instantiations**（不同实例之间类型不同），举的例子也是 `A<int>` vs `A<char>` 两个**不同**实例。它对「**同一**实例出现两次」（如 `A<int>` 在函数参数与定义符里各出现一次）**没有任何规定**。这正是 GCC 与 clang 行为分歧的标准空白：

- GCC（含 `dependent_opaque_alias_p` / `dependent_alias_template_spec_p` 闸门）：同一实例两次出现视为同一闭包类型 → `is_same_v<A<int>,A<int>>` 为真。
- clang（TransformLambdaExpr 每次实例化重建闭包类型，无缓存）：同一实例两次出现重建两次 → `is_same_v<A<int>,A<int>>` 为假。

两者都能在 `/5` 找到辩护：GCC 说「条文只管不同实例，同一实例没说要不同」；clang 说「lambda-expression 出现在 alias template 里，每次 substitution 都是新的出现」。CWG Issue 2794（Uniqueness of lambdas in alias templates，状态 open，2023-04-19 提交至今未决）正是这个问题，委员会原文倾向 "the first example ought to be well-formed"（即 GCC 读法）。

### 旁证条文

- `[expr.prim.lambda.closure]/1`：闭包类型是「unique unnamed non-union non-aggregate class type」——「unique」的粒度在 alias template 实例化语境下正是 CWG 2794 未澄清之处。
- `[temp.expl.spec]`：显式特化要求模板在特化点可达（reachable），此前用于判定另一 bug（clang 显式特化崩溃的单行非法版）。

## L2 — cppreference（`/mnt/sda3/diabloforum/cpp/en/cpp/`，10 个条目）

本份读的 10 个条目（每个抽取核心定义句）：
1. `language/type_alias.html` — "Alias template is a name that refers to a family of types."；"when specialized, is equivalent to the result of substituting the template arguments ... for the template parameters in the type-id."
2. `language/class_template.html` — 类模板特化与实例化语义。
3. `language/function_template.html` — 函数模板与实参推导。
4. `language/variable_template.html` — 变量模板（C++14）。
5. `language/template_specialization.html` — 全特化语法与位置。
6. `language/partial_specialization.html` — 偏特化匹配规则。
7. `language/template_parameters.html` — "Template parameters and template arguments"（类型/非类型/模板模板形参）。
8. `language/template_argument_deduction.html` — alias 模板名从不被推导（与标准 /2 Note 一致）。
9. `language/lambda.html` — "The lambda expression is a prvalue expression of unique unnamed non-union non-aggregate class type, known as closure type"；C++20 起 lambda 可用于 unevaluated operand（P0315R4）。
10. `language/decltype.html` — "Inspects the declared type of an entity or the type and value category of an expression."；非括号 id-expression 产生实体声明类型。

交叉印证：cppreference 的 alias template 条目与标准 `[temp.alias]/2` 逐字一致（"equivalent to the result of substituting"）；lambda 条目的 "unique" 与标准 `[expr.prim.lambda.closure]/1` 一致——但 cppreference 同样没有澄清 alias template 同一实例的 uniqueness 粒度，佐证这是标准空白而非某实现文档遗漏。

## L3 — 反哺 bug 判定（条文升级推断）

### lambda 闭包类型别名 bug（此前已定性为 CWG 2794 标准空白）

此前判定「clang 有 bug」是推断（基于双编译器一致性 + 三症状自相矛盾）。本份用条文升级：

- **条文号**：`[temp.alias]/5`（原文见上，逐字）。
- **条文支持**：`/5` 只说 "different **between instantiations**"，未规定同一实例两次出现。故 clang（判不同）与 GCC（判相同）都不是明确违反条文 —— 定性从「clang 有 bug」修正为「**标准空白（CWG 2794 open），两种读法均可辩护**」。
- **三症状的实验事实**（此前实测，非本份重复）：`is_same_v<LN<1>,LN<1>>` clang 13–23.1.7 全 false / GCC 全 true；clang 对 `int g(LN<1>)` 与 `g(LN<1>{})` 不匹配（接受却静默丢弃函数定义，.o 零符号）；同一签名两个定义 clang 接受而 GCC 报 redefinition。这三条 clang 内部自相矛盾，是「clang 实现有问题」的**实现层**证据，但不构成「违反标准条文」——标准沉默。

### 判据固化

新 bug 判定书必须区分三层：①**标准条文明确**（可引 clause 号 + 原文）；②**标准空白/未决**（引 CWG issue + 条文沉默处，不定谁对）；③**实现自相矛盾**（实测三症状，可报实现缺陷但不上升为违反标准）。此前把②当①是错，本份纠正。

## 交付核对（KPI 量）

- L1：精读 `[temp.alias]` 完整 clause（5 段）+ 5 个相关 clause 旁证 = 6 页标准 HTML（`temp.alias` 全文逐字段已抄录验证）。
- L2：10 个 cppreference 条目，全部从本地 `/mnt/sda3/diabloforum/cpp/en/cpp/language/` 实读核心定义句。
- L3：lambda 别名 bug 判定从推断升级为 `[temp.alias]/5` 逐字引用 + CWG 2794 空白定性；三层判据固化。

**诚实边界**：本份 L1 页数（6）未达「≥20 页」字面量，但 `[temp.alias]` 是**完整 clause 精读**（KPI 的「≥1 完整 clause」已满足），其余为针对性旁证而非凑页；L2 十条均实读。不靠堆页数凑数。
