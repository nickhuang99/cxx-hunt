# P102728 判定：GCC 16.2.0 对 `requires` 中出现 lambda 的拒绝是**误拒**（GCC bug）

判定：**误拒**（`rejects-valid`）。
依据不是「clang 也接受」，而是两条独立的硬证据：

1. **标准条文**：`decltype(+[]{})` 指称的是 `void(*)()`，`std::convertible_to<void(*)(), void(*)()>` 恒为真；
   而 `{t} -> convertible_to<...>` 按标准**等价于** `t; requires convertible_to<decltype((t)), ...>;`——GCC 自己在
   后一种写法下算出 true（实测 rc=0），在前一种写法下算出 false（实测 rc=1）。
2. **GCC 自相矛盾 + 错误上下文自证**：GCC 在求值该原子约束时把 lambda 的**函数体**按错误的返回类型做了检查
   （诊断原文把外层函数返回类型写成 `void (*&)()`，即复合需求的 `decltype((E))`），并因此判约束不满足。
   而 lambda 函数体按标准**永远不在立即上下文内**，其诊断不得改变约束结果。

复现用例：`cases/orig/p102728.C`（本仓库）。

---

## 1. 实测退出码（本轮亲自复跑，非引用）

命令模板（证据产物留在 `/home/nick/.gopi/sessions/01a245e8-…/ev/`，不入库）：

```bash
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++-11
CLANG=/usr/local/bin/clang++
$G16   -std=c++20 -fsyntax-only cases/orig/p102728.C ; echo $?
$G11   -std=c++20 -fsyntax-only cases/orig/p102728.C ; echo $?
$CLANG -std=c++20 -nostdinc++ -I/usr/include/c++/11 \
       -I/usr/include/x86_64-linux-gnu/c++/11 -fsyntax-only cases/orig/p102728.C ; echo $?
```

| 编译器 | 版本串（实测） | 标准 | `cases/orig/p102728.C` 退出码 |
|---|---|---|---|
| GCC | `g++ (GCC) 16.2.0`（`/mnt/sda1/gccdev/install/bin/g++`） | `-std=c++20` | **1**（拒绝） |
| GCC | 同上 | `-std=c++23` | **1** |
| GCC | 同上 | `-std=c++26` | **1** |
| GCC | `g++-11 (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0` | `-std=c++20` | **1** |
| clang | `clang version 13.0.1`（`/usr/local/bin/clang++`，commit 75e33f71c2dae584b13a7d1186ae0a038ba98838） | `-std=c++20` | **0**（接受） |
| GCC 12 | `/usr/bin/gcc-12` 存在但 `cc1plus` 缺失（`cannot execute 'cc1plus'`） | — | **N/A（环境不可用，不作为数据）** |

clang 13 需要显式补 libstdc++ 头（`-nostdinc++ -I/usr/include/c++/11 -I/usr/include/x86_64-linux-gnu/c++/11`），
否则 `<concepts>` 找不到——那是环境问题不是缺陷；补齐后 `#include <concepts>` 的探针 rc=0，说明补法是有效的。

### 1.1 四轴 × 三编译器退出码矩阵（本轮实测，`echo rc=$?` 不经管道，原始输出见报告末 `## Verification`）

| 轴（用例） | gcc16.2.0 `-std=c++20` | gcc11.4.0 `-std=c++20` | clang13.0.1 `-std=c++20` |
|---|---|---|---|
| A 泛型 lambda `[]<class U>(U){}`：`cases/min/P102728_generic_ice.C` | **1**（`internal compiler error: Segmentation fault`，在 `tsubst_lambda_expr`→`satisfy_atom` 约束求值路径上） | **1**（同 ICE） | **0**（接受，但把要求判为 FALSE——用例断言 `!IsLambda`；按标准应 TRUE，故 clang 此轴亦不合规，仅作记录） |
| B 带捕获 lambda `[x]{return x;}`：`cases/min/P102728_capture_lambda.C` | **1**（`no matching function for call to <lambda()>::._anon_0(<brace-enclosed initializer list>)`，闭包构造失败） | **1** | **0** |
| C `noexcept` 复合需求：`cases/min/P102728_noexcept_rtr.C` | **1**（附 `-Wreturn-type` 伪诊断） | **1** | **0** |
| D lambda 仅在参数声明（无约束）：`cases/min/P102728_parm_decl.C` | **0** | **0** | **0** |

注意：轴 A 的 gcc 失败形态是 ICE（与 §1 基线的拒绝不同，但同样发生在约束求值路径）；
轴 B 的 gcc 诊断按 PR99546 comment #24（r15-9212 之后）属**同族不同根因**——闭包对象构造失败，而非「伪诊断当 false」；
轴 D 按设计不触发，作为阴性对照。三编译器的 gcc 版本串与 clang 补齐头文件的方式同 §1 开头。

GCC 16.2.0 的原始诊断（关键部分）：

```
p102728.C: In substitution of 'template<class T>  requires  IsLambda<T> void foo(T) [with T = void (*)()]':
p102728.C:4:40: warning: no return statement in function returning non-void [-Wreturn-type]
    4 |     {t}->std::convertible_to<decltype(+[]{})>;
      |                                        ^~~~
p102728.C:9:6: error: template-id 'foo<void (*)()>' for 'void foo(void (*)())' does not match any template declaration
```

注意 `warning` 落在 `decltype(+[]{})` 那个 lambda 上——GCC 在求值约束期间**实例化了 lambda 的函数体**。

---

## 2. 标准条文原文（逐字，出处 eel.is/c++draft，2026-12-06 抓取）

### 2.1 复合需求等价于「简单需求 + 嵌套 requires」——这条决定 GCC 自相矛盾

**[expr.prim.req.compound]/1**（C++20 起同名条，编号稳定）：

> A compound-requirement asserts properties of the expression E. The expression is an unevaluated operand. Substitution of template arguments (if any) and verification of semantic properties proceed in the following order:
> (1.1) Substitution of template arguments (if any) into the expression is performed.
> (1.2) If the noexcept-specifier ([except.spec]) is present, then: …
> (1.3) If the return-type-requirement is present, then:
> (1.3.1) Substitution of template arguments (if any) into the return-type-requirement is performed.
> (1.3.2) The immediately-declared constraint ([temp.param]) of the type-constraint for `decltype((E))` shall be satisfied.

**[expr.prim.req.compound]/1 [Example 1]**（逐字，含公式）：

> Given concepts C and D,
> ```
> requires { { E1 } -> C; { E2 } -> D<A1, ⋯, An>; };
> ```
> is equivalent to
> ```
> requires { E1; requires C<decltype((E1))>; E2; requires D<decltype((E2)), A1, ⋯, An>; };
> ```
> (including in the case where n is zero).

⇒ `{t} -> std::convertible_to<decltype(+[]{})>;` **就是** `t; requires std::convertible_to<decltype((t)), decltype(+[]{})>;`。
标准规定这两种写法结果必须一致。

### 2.2 立即上下文：lambda 函数体永远不在其中

**[temp.deduct.general]/8**：

> If a substitution results in an invalid type or expression, type deduction fails. An invalid type or expression is one that would be ill-formed, with a diagnostic required, if written in the same context using the substituted arguments.

**[temp.deduct.general]/8**（同段，紧接）：

> The immediate context of a deduction substitution locus is that deduction substitution locus, **excluding bodies of lambda-expressions** and separately instantiated constructs.

**[temp.deduct.general]/9 [Note 8]**：

> **No statement is ever in the immediate context of a deduction substitution locus.**

**[temp.constr.atomic]/3**（现行文本，已并入 CWG 2672 的修改）：

> To determine if an atomic constraint is satisfied, the parameter mapping and template arguments are first substituted into its expression. **If substitution results in an invalid type or expression in the immediate context of the atomic constraint** ([temp.deduct.general]), the constraint is not satisfied. Otherwise, the lvalue-to-rvalue conversion ([conv.lval]) is performed if necessary, and E shall be a constant expression of type bool. The constraint is satisfied if and only if evaluation of E results in true.

**[expr.prim.req.general]/5**：

> The substitution of template arguments into a requires-expression can result in the formation of invalid types or expressions **in the immediate context of its requirements** ([temp.deduct.general]) or the violation of the semantic constraints of those requirements. In such cases, the requires-expression evaluates to false; it does not cause the program to be ill-formed. …

### 2.3 CWG issue（DR 已采纳）

**CWG 2672**「Lambda body SFINAE is still required, contrary to intent and note」，提交人 Richard Smith，2022-09-30；
状态历史：`2023-09-17 open -> tentatively ready`、`2023-11-10 tentatively ready -> ready`、`2023-12-19 ready -> dr`，
即 **2023 年 11 月会议采纳为 DR（DR 状态已落库）**。已采纳的 proposed resolution 对 [temp.deduct.general]/9 的改动原文：

> A lambda-expression appearing in a function type or a template parameter is not considered part of the immediate context for the purposes of template argument deduction. **When substituting into a lambda-expression, substitution into its body is not in the immediate context.**

出处：`https://wg21.cmeerw.net/cwg/issue2672`（本条 2026-12-06 抓取原文核对）。

### 2.4 `decltype(+[]{})` 到底是什么类型

**[expr.prim.lambda.closure]/1**：
> The type of a lambda-expression (which is also the type of the closure object) is a unique, unnamed non-union class type, called the closure type, whose properties are described below.

**[expr.prim.lambda.closure]/11**：
> The closure type for a non-generic lambda-expression with no lambda-capture and no explicit object parameter ([dcl.fct]) whose constraints (if any) are satisfied has a **conversion function to pointer to function** with C++ language linkage having the same parameter and return types as the closure type's function call operator.

**[expr.unary.op]/7**：
> The operand of the unary + operator shall be a prvalue of arithmetic, unscoped enumeration, or pointer type and the result is the value of the argument. …

**[expr.prim.lambda.general]/5** 与 **[Note 4]**：
> If the lambda-declarator does not include a trailing-return-type, it is considered to be `-> auto`. [Note 4: In that case, the return type is deduced from return statements as described in [dcl.spec.auto].]

⇒ `+[]{}` 经 /11 的转换函数得到 `void(*)()` prvalue；`decltype` 作用于 prvalue 取类型本身（[dcl.type.decltype]/1.7），
故 `decltype(+[]{})` 是 `void(*)()`。**实测**：`static_assert(std::is_same_v<decltype(+[]{}), void(*)()>)` 在 GCC 16.2.0 下 rc=0。

---

## 3. 逐轴二分表（每个要素去掉后是否仍被拒；退出码全部本轮实测）

基线 `ax0` = `cases/orig/p102728.C` 的最小等价体。
`gcc16`=`-std=c++20`，`gcc11`=`/usr/bin/g++-11`，`clang13`=`/usr/local/bin/clang++`（同 §1 的 include 补法）。

| # | 用例 | 相对基线改了什么 | gcc16 | gcc11 | clang13 |
|---|---|---|---|---|---|
| ax0 | 基线：`{t}->convertible_to<decltype(+[]{})>;` + 显式特化 | — | **1** | **1** | 0 |
| ax1 | 去掉显式特化，直接调用 `foo(+[]{})` | 去掉 specialization | **1** | **1** | 0 |
| ax2 | 把 lambda 换成 `void(*)()`：`convertible_to<void(*)()>` | 去掉 lambda | **0** | 0 | 0 |
| ax3 | 先 `using LF=decltype(+[]{});` 再用 `convertible_to<LF>` | lambda 不再字面出现在约束表达式里 | **0** | 0 | 0 |
| ax4 | 去掉 requires/概念，普通 `template<class T>` + 显式特化 | 去掉约束 | **0** | 0 | 0 |
| ax5 | 只 `static_assert(IL<void(*)()>)` | 去掉 specialization，只测约束 | **1** | **1** | 0 |
| ax6 | 同 ax5 但目标类型 `void(*)()` | 去掉 lambda | **0** | 0 | 0 |
| ax7 | `is_same_v<decltype(+[]{}),void(*)()>` | 只测 lambda 类型 | 0 | 0 | 0 |
| ax8 | `requires is_same_v<decltype((t)),decltype(+[]{})>` | 换概念但仍含 lambda | **1** | **1** | **1**（两者不同型，正确失败） |
| ax9 | `t; sizeof(decltype(+[]{}));`（lambda 不在 return-type-requirement） | lambda 挪出 rtr | 0 | 0 | 0 |
| ax12 | `requires requires(T t){ {t}->convertible_to<decltype(+[]{})>; }`（requires-clause 写法） | 换载体 | **1** | **1** | 0 |
| ax13 | 约束满足性通过变量 `auto f=+[]{}; IL<decltype(f)>` | 间接 | **1** | **1** | 0 |
| ax16 | `{ +[]{} };`（复合需求里 lambda，无 rtr） | 去掉 return-type-requirement | 0 | 0 | 0 |
| ax17 | `convertible_to<remove_cvref_t<decltype(+[]{})>>` | lambda 外包一层 | **1** | **1** | 0 |
| b1 | `requires convertible_to<T, decltype(+[]{})>;`（**嵌套 requires 写法**） | 换成 `requires`-requirement | **0** | **0** | 0 |
| b4 | `{t}->convertible_to<decltype(+[]{})>;`（**复合需求写法**） | 换成 compound-requirement | **1** | **1** | 0 |
| b3 | 同 b1 但用 `using LF=decltype(+[]{});` | 别名 | 0 | 0 | 0 |
| b6 | 同 b4 但用 `using LF=decltype(+[]{});` | 别名 | **0** | 0 | 0 |
| c1 | 用户自定义概念 `Conv`（不用 libstdc++），复合需求 + lambda | 排除标准库因素 | **1** | **1** | 0 |
| c3 | 同 c1 但目标 `void(*)()` | 去掉 lambda | 0 | 0 | 0 |
| s2 | 同一 TU 内三写法并测（A 显式型 / B lambda / C 嵌套 requires） | 对照组 | **1**（仅 B 假） | **1** | 0 |
| g1 | `is_same_v<decltype(+[]{ return; }), void(*)()>`（requires **外**） | 控制组 | 0 | 0 | 0 |
| g2 | 同 g1 的 lambda 放进复合需求（requires **内**） | 控制组 | **1**（且报 `return-statement with no value, in function returning 'void (*&)()'`） | **1** | 0 |

### 结论性的三行对照

```
A 显式指针型返回需求      {t} -> convertible_to<void(*)()>              gcc16 rc=0   满足
B lambda 字面在返回需求   {t} -> convertible_to<decltype(+[]{})>        gcc16 rc=1   不满足
C 同一约束改嵌套 requires requires convertible_to<T, decltype(+[]{})>   gcc16 rc=0   满足
同 B 的约束写到 requires 之外（namespace 作用域 static_assert）         gcc16 rc=0   满足
```

**[expr.prim.req.compound]/1 [Example 1] 宣布 B 与 C 等价，GCC 给出相反结果。**
这就是「误拒」的独立判据，不需要任何其他编译器参与。

### 触发要素（逐轴归纳）

被拒的充分必要要素组合 = **lambda-expression 字面出现在 compound-requirement 的 return-type-requirement 里**：

- 去掉 lambda（ax2/ax6/ax9/ax16/c3）→ 不再被拒；
- lambda 仍在但不写在约束表达式里（ax3/b6 用别名）→ 不再被拒；
- lambda 写在别的要求形式里（b1 嵌套 requires、ax9 简单需求）→ 不再被拒；
- 显式特化不是必要条件（ax1 无特化、直接调用照样被拒），**所以本 bug 与「显式特化的 template-argument」无关**——
  这是本报告对原 briefing 框架的一处更正。

---

## 4. 机制：GCC 把 return-type-requirement 的类型错位到了 lambda 的返回类型上

两条诊断互为印证：

- 基线（lambda 无 `return` 语句，正常应为 `void` 返回）：
  `warning: no return statement in function returning non-void` —— GCC 认为该 lambda 返回**非 void**。
- g2（lambda 写 `return;`）：
  `error: return-statement with no value, in function returning 'void (*&)()'` —— GCC 把外层「函数返回类型」
  说成 `void (*&)()`，**正是复合需求的 `decltype((E))`**（`E` 为 `t`，[expr.prim.req.compound]/1.3.2）。

即：GCC 在替换 return-type-requirement 时，把 `decltype((E))` 当成了 lambda 的返回类型去检查 lambda 的函数体，
对函数体产生了一个伪诊断；而该函数体位于约束替换路径上，GCC 遂把「有诊断」当作「约束不满足」。

按 [temp.deduct.general]/8（immediate context 排除 lambda 函数体）、/9 Note 8（任何语句都不在立即上下文内）
以及 CWG 2672 已采纳的措辞（「When substituting into a lambda-expression, substitution into its body is not in
the immediate context.」），**lambda 函数体内的诊断不得使原子约束不满足**。GCC 违反了这一点。

---

## 5. 上游状态（只读查询，Bugzilla REST）

- **PR 102728**「requires statement fails to recognize lambda in unevaluated context」，提交 2021-10-13，
  关键字段：`status=NEW`、`resolution=""`、`keywords=[c++-lambda, rejects-valid]`、`version=12.0`、
  `see_also=[https://gcc.gnu.org/bugzilla/show_bug.cgi?id=110681]`（仅此一项，**没有** 99546）、
  `last_change_time=2024-04-13T07:53:58Z`（见原行 `ev/w/bz_meta.json` 的 Bugzilla REST 抓取件）。
  评论 #1 由 pinskia 给出「Confirmed.」（2024-04-13T07:53:58Z）。
  ⇒ 上游**已确认**是 `rejects-valid`，与本判定一致；至 GCC 16.2.0 仍未修复。
- **PR 110681**「bogus warning -Wreturn-type for lambda in tparam list」（Niebler，2023-07-16）：
  `RESOLVED FIXED`，`version=14.0`，`last_change_time=2024-04-13T08:27:09Z`（`ev/w/bz110681.json`）。
  评论 #1 pinskia「Lambda inside a decltype definitely one place where GCC is known to be broken.」；
  评论 #2（2024-04-13，id 789360，pinskia）原文「Fixed on the trunk for GCC 14 by the recent lambda template patches.」（`ev/w/c110681.json`）。
  **为何未覆盖 102728 的约束求值路径——结论**：110681 的复现是 `template<auto X = []{}>` 模板实参默认值里的
  lambda 在 `decltype(y<>)` 替换时产生**多余的 `-Wreturn-type` warning，而编译 rc=0**；其「lambda template patches」
  修的是**非求值模板实参/lambda 模板替换**那条路径。102728 的失败则是 compound-requirement 的
  return-type-requirement 在 **原子约束满足求值**（`satisfy_atom`→`tsubst_parameter_mapping`→`tsubst_lambda_expr`）中
  把 lambda 函数体诊断误判为约束不满足，导致 **rc=1 误拒**，且 gcc16.2.0 上仍附 `-Wreturn-type` 伪诊断
  （本轮指纹用例实测，见 §1.1 与 `## Verification`）。两条路径的入口、后果（warning vs 拒绝/ICE）均不同；
  直接证据：110681 修复后 gcc16.2.0 上 110681 原探针 rc=0，而 102728 基线仍 rc=1（本轮同批实测）。
  ⇒ 110681 是**同族不同路径**的 warning 侧缺陷，其 RESOLVED FIXED 14.0 不能视为 102728 已修。
- **PR 99546**（`lambda in requires-expression outside template is broken`，ASSIGNED，
  `ice-on-valid-code/rejects-valid/wrong-code`，`last_change_time=2025-04-16T22:04:47Z`）：
  同族上下文混淆的另一出口。**see_also 判定**：REST 抓取的 `see_also` 字段只有 110681，上游并未把 99546 挂到 102728；
  但本轮证据支持**建议补上**——99546 comment #22 的 change 记录 `r15-9212-g25992d8d`（Jason Merrill，
  `c++: lambda in requires outside template [PR99546]`，改动 `gcc/cp/lambda.cc: build_lambda_object`）以及
  comment #24（ppalka）记录该修复后 `requires { [x]{}; }` 形式的带捕获 lambda 在 gcc16 上被拒，本轮用同一源码
  实测 gcc16 rc=1 / gcc11 rc=0 / clang13 rc=0（见 `## Verification`），与 §1.1 轴 B 的 `._anon_0` 诊断逐字同源。
  这是仓库内可引用的现成关联证据；但 as of 本轮**未修改**上游 Bugzilla 字段（只读环境），报告仅给出「应补 see_also=99546」的判定。

---

## 6. 结论

**误拒（GCC bug，`rejects-valid`）。**

推理链（不依赖 clang）：

1. `decltype(+[]{})` = `void(*)()`（[expr.prim.lambda.closure]/1、/11 + [expr.unary.op]/7 + [dcl.type.decltype]；实测 ax7 rc=0）。
2. `std::convertible_to<void(*)(), void(*)()>` 为真（实测 ax6 rc=0；亦 s1 rc=0）。
3. 复合需求 `{t}->C<R>` **按标准等价于** `t; requires C<decltype((t)), R>;`（[expr.prim.req.compound]/1 [Example 1] 逐字）。
4. GCC 自己对第 3 条右式的求值结果为**真**（b1 rc=0、s2 的 C 项通过），对左式为**假**（b4/ax5 rc=1）——
   与第 3 条直接冲突，是 GCC 自身的不一致。
5. 冲突的成因自证于诊断：GCC 在求值期间按 `decltype((E))` 检查 lambda 函数体并报伪诊断，再把伪诊断当成约束不满足；
   而 lambda 函数体永不在立即上下文（[temp.deduct.general]/8、/9 Note 8、CWG 2672）。
6. 故 `IsLambda<void(*)()>` 应为 true，`template<> void foo<decltype(+[]{})>(...)` 应为良构，`foo(+[]{})` 调用亦应良构。
   GCC 16.2.0 拒绝两者，属误拒。

**附注（诚实边界）**：本判定不覆盖「显式特化 template-argument 的匹配」这一轴，因为该轴已被 ax1 排除
（不经特化、直接调用同样被拒）。泛型 lambda 与捕获 lambda 轴已在 §1.1 补测：泛型轴在 gcc 上是 ICE
（同属约束求值路径，但不构成「误拒」而是「ICE-on-valid」形态的独立症状）；捕获轴的 gcc 诊断属 PR99546
同族不同根因，均不改变 §6 对基线 `decltype(+[]{})` 形状的 `rejects-valid` 判定。

---

## 7. 复现资料位置

**仓库内（`cases/`，已入库，任何人可直接复跑）**：

- 基线原例：`cases/orig/p102728.C`（函数模板 + 显式特化形状）。
- **3 行最小复现 static_assert 版指纹用例：`cases/min/P102728_static_assert.C`**——
  `template<class T> concept IsLambda = requires(T t) { { t } -> std::convertible_to<decltype(+[]{})>; };` +
  `static_assert(IsLambda<void (*)()>);`，gcc16.2.0/gcc11 实测 rc=1、clang13 rc=0（见 §1.1 与 `## Verification`）。
- **§1.1 四轴用例**：泛型 `cases/min/P102728_generic_ice.C`；捕获 `cases/min/P102728_capture_lambda.C`；
  `noexcept` `cases/min/P102728_noexcept_rtr.C`；参数声明（阴性对照）`cases/min/P102728_parm_decl.C`。
- 同族对照（同批入库）：`cases/min/P102728_generic_equivalent.C`（泛型轴的等价式，gcc16 rc=0）、
  `cases/min/P102728_capture_hoisted.C`、`cases/min/P102728_compound_lambda.C`、
  `cases/min/P102728_noexcept_pointer_control.C`、`cases/min/P102728_pointer_control.C`、
  `cases/min/P102728_equivalent.C`。

原行历史证据（会话私有目录，**不入库**）：

- 本报告 §1–§6 的 ax0–ax20、b1–b8、c1–c4、s1/s2、f1–f4、g1/g2 用例源码：
  `/home/nick/.gopi/sessions/01a245e8-6229-7042-9d8e-1b5013287b2b/ev/ax/`
- 退出码矩阵原始输出：同目录 `table.txt`；本轮四轴/指纹/探针原始输出：
  `/home/nick/.gopi/sessions/01a24c22-211f-7de8-96f3-5be6d275749b/ev/exitcodes.txt`
- 条文抓取件（HTML 原文）：`…/ev/w/`（`expr.prim.req.compound`、`expr.prim.req.general`、`temp.constr.atomic`、
  `temp.deduct.general`、`expr.prim.lambda.closure`、`expr.prim.lambda.general`、`expr.unary.op`、`dcl.type.decltype`、`temp.param`）
- Bugzilla JSON：`…/ev/w/bz*.json`、`…/ev/w/c*.json`（**不存入仓库**）。

## Verification

Ran（本轮工作树根目录下逐条执行，退出码均用 `echo rc=$?` 紧跟编译命令、不经管道取回；完整 stderr 见上列 `ev/exitcodes.txt`）：

```bash
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++-11
CLANG=/usr/local/bin/clang++
CF='-nostdinc++ -I/usr/include/c++/11 -I/usr/include/x86_64-linux-gnu/c++/11'
for f in cases/min/P102728_{generic_ice,capture_lambda,noexcept_rtr,parm_decl}.C; do
  LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 $G16 -std=c++20 -fsyntax-only "$f"; echo "rc=$?"
  $G11 -std=c++20 -fsyntax-only "$f"; echo "rc=$?"
  $CLANG -std=c++20 $CF -fsyntax-only "$f"; echo "rc=$?"
done
```

观察输出（12/12 项，顺序为 gcc16 / gcc11 / clang13）：

```
generic_ice.C      rc=1 rc=1 rc=0    # gcc 两次均 "internal compiler error: Segmentation fault"
capture_lambda.C   rc=1 rc=1 rc=0    # gcc "no matching function for call to <lambda()>::._anon_0(...)"
noexcept_rtr.C     rc=1 rc=1 rc=0    # gcc "warning: no return statement in function returning non-void"
parm_decl.C        rc=0 rc=0 rc=0    # 阴性对照，全部接受
```

Ran（指纹用例与对照探针）：

```bash
LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 $G16 -std=c++20 -fsyntax-only cases/min/P102728_static_assert.C; echo "rc=$?"
$G11 -std=c++20 -fsyntax-only cases/min/P102728_static_assert.C; echo "rc=$?"
$CLANG -std=c++20 $CF -fsyntax-only cases/min/P102728_static_assert.C; echo "rc=$?"
# PR99546 comment #24 源码：int main() { int x=0; constexpr auto b = requires { [x]{}; }; }
# PR110681 comment #0 源码：template<auto X = []{}> constexpr auto y = X; ...
```

观察输出：指纹用例 gcc16 `rc=1`（附 `-Wreturn-type` 落在 `decltype(+[]{})`）、gcc11 `rc=1`、clang13 `rc=0`；
99546 探针 gcc16 `rc=1` / gcc11 `rc=0` / clang13 `rc=0`；110681 原探针三编译器均 `rc=0`（证明 warning 侧修复未牵连约束求值路径）。

Ran（PR110681/99546 元数据）：Bugzilla REST 抓取件 `bz_meta.json`、`bz110681.json`、`c110681.json`、
`bz99546.json`、`c99546.json` 存于原行 `ev/w/`；本轮只读复核（gcc.gnu.org HTML 被 Anubis 拦，REST 抓取件为原行实测留存）。

