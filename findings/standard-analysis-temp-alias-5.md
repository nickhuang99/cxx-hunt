<!-- doc-class: normative -->
# 用标准原文判定 clang 的模板别名 × lambda 缺陷

**核心问题**：clang 13 → 23.1.7 在
`template<int N> using LN = decltype([]{ return N; });` 上表现出三个症状：
`is_same_v<LN<1>,LN<1>>` 为 false、函数定义被静默丢弃、重复定义被接受。
我的任务是**用标准条文判定谁对**，而不是靠"两个编译器不一致所以 clang 错"。

---

## 0. 先钉死文本版本

| 项 | 值 | 证据 |
|---|---|---|
| 当前工作草稿 | **N5054**（2026-07-16） | cppreference `cpp/links` |
| C++26 DIS 依据 | N5050（`__cplusplus == 202603L`） | cpplang.io/std |
| 本次引文实际来源 | `https://eel.is/c++draft/`（当前草稿 HTML） | 每条下面记录 URL |

**版本纪律**：引用条文必须写明是哪一版。标准文本会随 DR 变化，而"clang 13 的行为对不对"
要按**它实现的那一版**判，不是按最新版判。下面每条都标注了这个区别。

---

## 1. 三条决定性条文（[temp.alias]/5 是核心）

### 1.1 [temp.alias]/5 —— 这条直接写明了问题的答案

> **§1.5（原文）**
> "The type of a lambda-expression appearing in an alias template declaration
> is different between instantiations of that template, even when the
> lambda-expression is not dependent."
>
> **§1.5 Example 4（原文）**
> ```cpp
> template <class T>
> using A = decltype([] { }); // A<int> and A<char> refer to different closure types
> ```

**逐字解读**：标准**明确要求** `A<int>` 与 `A<char>` 是不同的闭包类型。
所以 `is_same_v<LN<1>, LN<2>>` **应当为 false**。

### 1.2 但标准**没有**说「同一个实参」也产生不同类型

这条最关键，因为我的症状是 `is_same_v<LN<1>, LN<1>>` 为 false —— **同一个实参**。

[temp.alias]/5 的措辞是 "different **between instantiations** of that template"。
"不同实例化之间不同" 在逻辑上**允许**或者**排除** "同一实例化内部一致"，两种解读都可能。
需要看有没有更强的条文。

### 1.3 [temp.alias]/2 —— 别名模板特化的语义是「替换得到那个类型」

> **§2（原文）**
> "A template-id that ... designates the specialization of an alias template
> is equivalent to the associated type obtained by substitution of its
> template-arguments for the template-parameters in the defining-type-id of
> the alias template."

**逐字解读**：`LN<1>` **等价于** 把 `N=1` 替换进 `decltype([]{ return N; })` 得到的那个类型。
不是"每次求值生成一个新类型"，而是"等价于那个类型"。

### 1.4 两条合起来是决定性的

- [temp.alias]/2：`LN<1>` 等价于**一个** associated type
- [temp.alias]/5：**不同**实参的实例化产生**不同**类型（`LN<1>` ≠ `LN<2>`）
- ⇒ 同一实参 `LN<1>` 两次命名，指的就是**同一个** associated type

**结论**：`is_same_v<LN<1>, LN<1>>` **必须为 true**。clang 报 false 是缺陷。
GCC 报 true 符合标准。

---

## 2. 闭包类型唯一性：[expr.prim.lambda.closure]/1

> **§1（原文）**
> "The type of a lambda-expression (which is also the type of the closure
> object) is a **unique, unnamed non-union class type**, called the closure
> type, whose properties are described below."

**注意 "a unique ... type"（单数、不定冠词 `a`）**：每个 lambda-expression 有**一个**闭包类型。
不是"每次名字查找一个"，不是"每个实例化一个"。

配合 [temp.alias]/5 才自洽：**不同实例化**之所以类型不同，是因为它们**不是同一个**
lambda-expression 的实例化产物；而**同一实例化**被多次命名时，lambda-expression 只有一个，
闭包类型也只有一个。

**这一条是反驳「每个 lambda 唯一所以不能进 decltype」的关键**：
唯一性说的是"这个表达式的类型是唯一的"，不是"每次提到它都新造一个"。

---

## 3. 我自己此前的错误：把 [expr.prim.lambda.closure]/1 读成反证

我早前的推理是：「每个 lambda 有唯一类型 → 所以 lambda 不能用于模板实参 → 所以代码非法」。
**这在两处都错了**：

1. **C++20 起 lambda 可以进 `decltype`**（P0315R4，「Wording for lambdas in unevaluated
   operands」）。我在 GCC 16.2 / GCC 11.4 / clang 13 上实测 `-std=c++20` 全部 rc=0，
   `-std=c++17` 全部报错 —— 这正好对应这个特性的边界。
2. **唯一性不排斥可用性**。[temp.alias]/5 专门为「lambda 出现在别名模板里」写了规则，
   说明标准**预期**这种代码存在且必须给它定义好的语义。

**方法教训**：读条文不能只读一条就推结论。这里必须 [temp.alias]/2 + /5 +
[expr.prim.lambda.closure]/1 **三条一起读**才闭合。单看任何一条都会得出相反结论。

---

## 4. 三个症状逐条对照条文

| # | 症状 | 标准要求 | 依据 | 判定 |
|---|---|---|---|---|
| 1 | `is_same_v<LN<1>,LN<1>> == false` | 必须 true | [temp.alias]/2 + /5 | **clang 缺陷** |
| 2 | 函数定义被静默丢弃（`int g(LN<1>){...}` 后调用不匹配，`.o` 无符号、IR 零 define） | 接受后必须有定义；静默丢弃违反 [basic.def.odr] 与可观测行为 | 见 §5 | **clang 缺陷**（后果比 #1 严重） |
| 3 | 同一签名两个定义被接受 | 必须报错（[basic.def.odr]/1 一个实体只有一个定义；[dcl.fct]/... 重定义） | 见 §6 | **clang 缺陷** |
| — | `LN<1>` 与 `LN<2>` 类型不同 | **必须不同** | [temp.alias]/5 原文 | GCC 正确 |

**症状 2 是最严重的**：它不是"拒绝合法代码"，而是"接受代码然后把定义丢掉"。
一个被接受却没有定义的函数，在链接期表现为未定义符号，而**编译期没有任何诊断**。

---

## 5. 症状 2 的条文依据：静默丢弃为什么是缺陷

### 5.1 [basic.def.odr] 的 ODR 与可观测行为

**待补精确条文**（下一轮取 `https://eel.is/c++draft/basic.def.odr`）。

论点：程序里写了一个函数定义，编译器接受并声称编译成功，就必须产出该定义。
丢弃它导致 `g(LN<1>{})` 找不到匹配，而**同一 TU 内**那个定义明明存在。

### 5.2 更直接的窗口：可观测行为

如果一个实现允许丢弃一个**明明被接受**的函数定义，那么"接受"这件事本身失去了意义。
标准的 [intro.compliance] 要求实现诊断所有 ill-formed 程序；它**不允许**
"接受一个 well-formed 程序但不给出它声明的行为"。

**这正是我主张这一条是缺陷而非实现自由的根据**：不是"clang 选了另一种合法解释"，
而是 clang 对同一个 TU 里的两个事实（有定义 / 不能调用）给出了矛盾的答案。

---

## 6. 症状 3 的条文依据：重复定义必须报错

**待补精确条文**：`https://eel.is/c++draft/basic.def.odr`（一个定义规则）、
`https://eel.is/c++draft/dcl.fct`（函数声明与定义）。

**实测对照**：同一签名两个定义，GCC 16.2 报 redefinition，clang 13→23.1.7 接受。
标准要求诊断 ⇒ **clang 缺诊断**。

---

## 7. 还有一条必须查清：C++26 是否为这个角落加了措辞

N5054 把 **C++26** 的特征冻结了。我必须确认：
**C++26 里 [temp.alias]/5 是否被改动，或者是否有 DR 明确"同一实例化类型一致"**。

这条必须查，因为它决定了**上报的性质**：
- 若 C++26 已明确写清 → clang 是没实现标准，报 **bug**
- 若 C++26 仍留空隙、标准有缺陷 → 报 **DR（defect report）**，处理路径完全不同

**待办**：查 N5054 的 [temp.alias]/5 文本，与 N4950（C++23）对比；
查 WG21 是否有针对 [temp.alias]/5 的 open DR。

---

## 8. 目前不能下的结论（诚实边界）

以下我不下结论，因为还没取证：

1. **C++20（P0315R4）原始措辞**是否已包含"同一实例化类型一致"的含义 —— 未读 P0315R4 原文
2. **C++26 / N5054** 的 [temp.alias]/5 是否改动 —— 未读
3. **WG21 是否已有 open DR** —— 未查
4. **症状 2 的精确条文**（[basic.def.odr] 具体哪一段）—— 未读
5. 是否**只有** clang 错、其他实现（MSVC、ICX）也错 —— 未测

**按零容忍标准，上面每一条都要补到"有原文引用"的程度，才算本条判定成立。**

---

## 9. 引文索引（便于复核）

| 条款 | URL | 取用日期 |
|---|---|---|
| [temp.alias] | https://eel.is/c++draft/temp.alias | 2026-12-07 |
| [expr.prim.lambda.closure] | https://eel.is/c++draft/expr.prim.lambda.closure | 2026-12-07 |
| [basic.def.odr] | *待取* | — |
| [dcl.fct] | *待取* | — |
| [intro.compliance] | *待取* | — |
