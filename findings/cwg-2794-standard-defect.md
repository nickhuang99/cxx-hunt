<!-- doc-class: normative -->
# CWG Issue 2794：这个缺陷属于标准，而不属于 clang

**结论先行（会推翻我此前的定性）**：

我此前把 clang 的行为定性为「clang 的缺陷」。**这个定性是错的。**
正确的定性是：**这是 CWG Issue 2794，状态 open，标准文本本身有缺陷**。
clang 的行为是标准文本的一个合法（但不幸的）读法，GCC 的是另一个。

**这不是我在替 clang 开脱** —— 下面的证据是标准委员会自己的评估原文。

---

## 1. 决定性证据：CWG 2794 的原文

来源：`https://cplusplus.github.io/CWG/issues/2794.html`（CWG Issues List revision 121b，2026-11-21）

| 字段 | 值 |
|---|---|
| 编号 | **2794** |
| 标题 | **Uniqueness of lambdas in alias templates** |
| 状态 | **open** |
| 章节 | 13.7.8 [temp.alias] |
| 提交人 | Ilya Biryukov |
| 日期 | 2023-04-19 |

**Issue 正文的第一个例子，与我的用例完全相同**：

```cpp
template<class T> using A = decltype([]{});
static_assert(std::same_as<A<int>, A<int>>);
```
> "There is implementation divergence: **GCC and MSVC accept, clang rejects.**"

**Issue 的自我评估（这句是关键）**：
> "The outcome seems unfortunate; **the first example ought to be well-formed.**"

**委员会认为 clang 的做法不对，而标准文本允许它这样做。**

---

## 2. Issue 自己给出的机制：为什么标准文本解释不清

Issue 引了两条互相冲突的条文：

**13.7.7.2 [temp.over.link] paragraph 5**：
> "Two lambda-expressions are never considered equivalent."

**13.7.8 [temp.alias] paragraph 2**：
> "When a template-id refers to the specialization of an alias template,
> it is equivalent to the associated type obtained by substitution of its
> template-arguments for the template-parameters in the defining-type-id
> of the alias template."

**Issue 的推论**：
> "This means that a template-id referring to an alias template
> **performs a fresh substitution each time it appears. There is no concept
> of instantiating an alias template to produce an alias declaration.**"

**这就是 clang 行为的来源**：每次出现 `A<int>` 都做一次**新的替换**，每次替换产生一个**新的 lambda-expression**，
而两个 lambda-expression 从不相等 ⇒ 两个类型不同。

**但同一个 Issue 又把它判为不幸**，因为「本该 well-formed」。

**所以：条文自相矛盾，这个矛盾被登记为 open issue，尚未解决。**

---

## 3. 我的三个症状，逐条对应 Issue 中的哪一条

**Issue 的 Additional notes（2025-01）给出了四个实现分歧点，我全部实测了**：

### 症状 1：`is_same_v<LN<1>,LN<1>>` —— Issue 的第一个例子

**Issue 原文**：
```cpp
template<class T> using A = decltype([]{});
static_assert(std::same_as<A<int>, A<int>>);
```
> "GCC and MSVC accept, clang rejects."

**我的实测（clang 17.0.6 / GCC 16.2.0，`-std=c++20`）**：
```
clang++: error 2 行（static_assert 失败）
g++    : error 0 行
```
✅ **完全复现 Issue 的例子与分歧方向。**

### 症状 2：定义被静默丢弃 —— 这是第一个例子的**后果**，不是独立缺陷

**我的实测（clang 17.0.6）**：
```
$ clang++ -std=c++20 -c s2.cxx
s2.cxx:3:20: error: no matching function for call to 'g'
s2.cxx:2:5: note: candidate function not viable:
        no known conversion from 'LN<...>' to 'LN<...>' for 1st argument
```

**这条诊断是本报告最强的证据**：clang 打印出的两个类型文本**完全相同**（都是 `LN<...>`），
却判定它们之间**没有转换**。

**机制**：`g(LN<1>)` 声明时 `LN<1>` 被替换一次；`main` 里 `LN<1>{}` 又被替换一次；
两次替换产生两个不同闭包类型 ⇒ 参数类型不匹配 ⇒ 声明了但永远无法调用。

**所以症状 2 不是「clang 丢了定义」，而是「clang 认为参数类型是不同的类型」。**
同一件事，从调用点看像「定义消失」。

### 症状 3：重复定义被接受 —— Issue 的第三个例子

**Issue 原文**：
```cpp
template<typename T> using A = decltype([]{});
template<typename T> void f(A<T>) {}
template<typename T> void f(A<T>) {} // Duplicate definition?
```
> "**MSVC and gcc reject as a redefinition; clang and EDG accept.**"

**我的实测**：
```
clang++: 无诊断 (rc=0)
g++    : error: redefinition of 'int g(LN<1>)'
```
✅ **完全复现，方向一致。**

**关键理解**：在 clang 的读法下，两个 `g(LN<1>)` 是**两个不同的签名**，
所以接受它们**在 clang 自己的逻辑里是自洽的**，不是「漏检重定义」。
它和症状 1 是同一个根因的两个面孔。

### 症状 4：函数链接性与 mangle 名 —— Issue 的第四点，我实测到了更强的东西

**Issue 原文**：
> "Even if only a single definition is present, implementations differ about
> whether `f` has internal or external linkage and what properties the
> mangled name has."

**我的实测**：
```cpp
template<typename T> using A = decltype([]{});
A<int> f() { return {}; }
```
| 编译器 | `nm` 输出 |
|---|---|
| g++ 16.2.0 | `0000000000000000 t _Z1fv` （小写 `t` = internal linkage） |
| clang++ 17.0.6 | **（无任何符号）** |

**clang 比 Issue 描述的更极端**：Issue 说「链接性不同」，实测是 clang **根本不生成符号**。

**这仍然不是独立的 clang bug** —— 在 clang 的读法下，`A<int>` 是一个无链接性的闭包类型，
用它做返回类型的函数无法获得外部链接，于是被完整优化掉。**这是同一个根因的第三个后果。**

---

## 4. 正确的定性：这是标准缺陷，不是编译器缺陷

按零容忍标准，一个结论必须能被**条文或权威记录**支撑。这里是：

| 问题 | 答案 | 依据 |
|---|---|---|
| 这是已知问题吗？ | **是** | CWG 2794，2023-04-19 提交 |
| 有结论了吗？ | **没有，open** | Issue 状态 `open`，2026-11-21 仍 open |
| 委员会认为谁对？ | **clang 不对** | "the first example ought to be well-formed" |
| 那为什么不是 clang 的 bug？ | **因为标准文本允许 clang 的读法** | [temp.alias]/2 + [temp.over.link]/5 的「fresh substitution」读法 |

**区别很重要**，它决定上报路径：
- 若定性为「clang 缺陷」→ 向 LLVM 提 issue，LLVM 会回复「这是 CWG 2794，等标准」
- 若定性为「标准缺陷」→ 参与 CWG 2794 的讨论，提供实现数据

---

## 5. 我此前犯的错误，必须记录

### 错误 A：把「两个编译器不一致」当成「其中一个错」

我在 `lambda-closure-type-alias.md` 里用「GCC 接受而 clang 拒绝」作为 clang 有 bug 的主要论据。
**这个推理不成立**：实现分歧既可能是 A 错，也可能是 B 错，也可能是**标准没说清**。
第三种情况正是本例。

### 错误 B：只读条文的一部分就下结论

我最初读 [temp.alias]/2，得出「`LN<1>` 等价于一个 associated type，所以两次命名同一个类型」。
**这个读法漏了** [temp.over.link]/5「两个 lambda-expression 从不相等」，以及
「每次出现都做 fresh substitution」这个（Issue 记录的）标准读法。

**正确的做法**：读到一个角落的解释分歧时，**先查 CWG open issues**。
委员会已经在这个角落上工作了三年，这个信息是免费的。

### 错误 C：把症状 2、3 当成独立的更深缺陷

我此前写道「症状 2（静默丢弃定义）比症状 1 更严重，是独立的缺陷」。
**错**。实测诊断 `no known conversion from 'LN<...>' to 'LN<...>'` 证明它们完全同源。

**这是又一次「一个现象外推到另一个现象」** —— 与本轮 testsuite 那两次错误同一形状，
只是这一次发生在我自己的分析里。

---

## 6. 什么样的证据会让「clang 有 bug」这个定性重新成立

必须满足之一，否则不能这么说：

1. **CWG 2794 被决议为「同一实参必得同一类型」**，且 clang 仍未实现 → 那时是 clang bug
2. **找到 clang 内部的处理与 GCC 一致但输出不同的证据**（例如 clang 自己的 AST 里两个 `LN<1>` 是同一类型，
   但语义比较时用了不同节点）→ 那是 clang 实现 bug
3. **找到 clang 违反「所有 ill-formed 程序必须诊断」的证据** —— 但要先证明那个程序 ill-formed，
   而在 2794 未决议前这不可判定

**目前三条都不成立。** 所以当前定性只能是「标准缺陷，实现分歧」。

---

## 7. 下一步（要做的具体事）

1. **读 [temp.over.link]/5 原文**，确认「两个 lambda 从不相等」的确切措辞与适用范围
2. **查 CWG 1979**（2794 提到的相关 issue）—— 它提议区分 simple/complicated alias template
3. **查 P0315R4 原文**，看 2019 年写 [temp.alias]/5 时是否有过「同一实参」的讨论
4. **确认 C++26 / N5054 里 [temp.alias]/5 是否改动**（2794 仍 open 暗示未改，但要取证）
5. **MSVC 与 EDG 的行为**：我没有这两个编译器。Issue 说 MSVC 与 GCC 一致、EDG 与 clang 一致，
   这是 Issue 的记录，**不是我测的**，引用时必须标注为「Issue 记录」而非实测
6. **向 CWG 2794 提供实测数据**：我的 4 条实测（含 clang 无符号这一条）是 Issue 里没有的，
   对委员会判断「实现分歧的实际后果」有价值

---

## 8. 引文索引

| 来源 | URL | 取用 |
|---|---|---|
| CWG 2794 | https://cplusplus.github.io/CWG/issues/2794.html | 2026-12-07 |
| CWG 2794（镜像，含完整消息） | https://wg21.cmeerw.net/cwg/issue2794 | 2026-12-07 |
| [temp.alias] | https://eel.is/c++draft/temp.alias | 2026-12-07 |
| [expr.prim.lambda.closure] | https://eel.is/c++draft/expr.prim.lambda.closure | 2026-12-07 |
| [basic.def.odr] | https://eel.is/c++draft/basic.def.odr | 2026-12-07 |

**实测环境**（全部本机，非 godbolt）：
- clang 17.0.6：`/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++`（源码构建，assertions ON，check-clang 31018/0）
- GCC 16.2.0：`/mnt/sda1/gccdev/install/bin/g++`
- 语言模式：`-std=c++20`
- clang 需 `-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu`
