<!-- doc-class: normative -->
# 从源码看 clang 如何处理别名模板特化：AST 里没有那个节点

**这份文档记录一个从源码读出来的事实，它解释了我此前只能用「行为差异」描述的现象。**

---

## 1. 事实：clang 的 TypeNodes 里没有 AliasTemplateSpecializationType

clang 的 AST 类型节点清单由 TableGen 生成。权威来源是两个地方：

1. 构建生成物 `clang/include/clang/AST/TypeNodes.inc`
2. 生成它的 TableGen 源 `clang/include/clang/Basic/TypeNodes.td`

**实测（clang 17.0.6 构建产物，`/mnt/sda1/gccdev/clangdev/build/clang-17.0.6/tools/clang/include/clang/AST/TypeNodes.inc`）**：

```
$ grep -oP 'TYPE\(\K\w+' TypeNodes.inc | wc -l
75
$ grep -oP 'TYPE\(\K\w+' TypeNodes.inc | grep -i alias
（无输出）
```

**75 个类型节点，没有一个是 alias 相关的。**

这与我最初的假设相反 —— 我以为会有一个 `AliasTemplateSpecializationType` 节点（类似
`TemplateSpecializationType`）。**没有。**

## 2. 为什么这对 CWG 2794 是决定性的

如果 clang 有一个 `AliasTemplateSpecializationType` 节点，那么 `LN<1>` 是一个**具名节点**，
它的身份可以由结构化比较决定。**没有这个节点意味着**：

`LN<1>` 在 clang 里不是一个"类型"对象，而是**每次出现都展开成定义里的那个表达式**。
定义是 `decltype([]{ return N; })` —— 每次展开就**求值一次那个 lambda-expression**，
而每次求值产生一个**新的闭包类型**。

**这正是 CWG 2794 所说的 "fresh substitution each time it appears" 在实现层面的样子。**
Issue 说的是标准读法，这里看到的是 clang 如何把这个读法实现出来。

## 3. [temp.alias]/2 的直接后果

C++ 标准 [temp.alias]/2：
> "a template-id that designates the specialization of an alias template is equivalent to
> the associated type obtained by substitution of its template-arguments for the
> template-parameters in the defining-type-id"

"is equivalent to the associated type obtained by substitution" —— **每次命名都要做一次替换**。
替换的结果是 `decltype(...)`，而 lambda-expression 在 unevaluated operand 里仍然**唯一**
（[expr.prim.lambda.closure]/1：unique, unnamed class type；[temp.over.link]/5：两个 lambda-expression
从不相等）。

⇒ **每次替换得到不同的闭包类型。** 这是标准文本的直接推论，clang 忠实地实现了它。

## 4. 与 GCC 的对比（待补）

GCC 的行为是 `is_same_v<LN<1>,LN<1>>` 为 true。**GCC 的源码是怎么做的，我还没读。**
这是下一步必须做的事，因为在源码层面找到两边的差异，
才能确定"这是标准读法分歧"还是"某一方的实现选择"。

**不能只说"clang 没有那个节点"就下结论** —— 必须看 GCC 有没有对应的节点/缓存机制。
否则我就是在用 clang 的架构解释一个跨编译器的分歧。

## 5. 这次源码调查纠正了什么

我此前写「clang 把函数定义静默丢弃了」。**从源码看，这个描述是错的。**
没有"丢弃"这个动作。实际发生的是：

`g(LN<1>)` 的参数类型在**声明时**替换成闭包类型 A；`main` 里 `LN<1>{}` 在**调用时**
替换成闭包类型 B。A ≠ B，于是没有匹配的重载。
**从来没有"定义"被丢弃，是参数类型从来没有匹配过。**

**为什么这个区别重要**：一个是"编译器有 bug（丢了东西）"，另一个是"标准文本导致每次命名
产生新类型"。前者报 LLVM，后者报 CWG。**我一开始拿错了报告对象。**

## 6. 尚未回答（诚实边界）

| 问题 | 状态 |
|---|---|
| GCC 的实现在哪一层决定了同一实参得到同一类型？ | **未读源码** |
| clang 是否有意选择"不缓存"？有无注释说明？ | **未查** |
| 是否有 clang 的 review 讨论过这件事？ | **未查** |
| CWG 2794 之前（2019 年 P0315R4 落地时）clang 的实现是什么样？ | **需要 git 历史才能 bisect** |

最后一行是我要 clone 全历史的原因 —— **回答"clang 一直是这个行为吗"需要 git log，而不是版本矩阵。**

## 7. 环境与命令（可复现）

```bash
# 节点清单（权威：构建生成物）
grep -oP 'TYPE\(\K\w+' \
  /mnt/sda1/gccdev/clangdev/build/clang-17.0.6/tools/clang/include/clang/AST/TypeNodes.inc \
  | wc -l                                    # 75
grep -oP 'TYPE\(\K\w+' \
  /mnt/sda1/gccdev/clangdev/build/clang-17.0.6/tools/clang/include/clang/AST/TypeNodes.inc \
  | grep -i alias                            # 无输出

# 生成源
ls /mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src/clang/include/clang/Basic/TypeNodes.td

# Sema 的替换入口
grep -n "QualType Sema::SubstType" \
  /mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src/clang/lib/Sema/SemaTemplateInstantiate.cpp
```

**注意一个操作坑**：`TypeNodes.inc` **不在源码树里**（它是 TableGen 生成的），
所以 `grep -r` 源码树会 0 命中。我第一次就栽在这里，误以为找不到是因为名字猜错。
正确的查找顺序是：**先看构建产物，再回溯生成源**。
