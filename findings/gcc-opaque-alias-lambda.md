<!-- doc-class: normative -->
# 源码层面的答案：GCC 有一句注释直接写了这件事，clang 没有对应机制

**这是我从「观察行为」转向「读实现」之后的第一个真正收获。**
我此前用版本矩阵跑了几十个编译器，得到的结论是"clang 和 GCC 不一样"。
**读完源码才知道两边在做什么，以及为什么。**

---

## 1. GCC 的实现：一个明确为 lambda 写的特判

**文件**：`gcc/cp/pt.cc`，函数 `dependent_opaque_alias_p`（GCC 16.2.0，第 6879 行起）

```c
/* Return true if substituting into T would yield a different type than
   substituting into its expansion.  This predicate is usually checked
   alongside dependent_alias_template_spec_p.  */

bool
dependent_opaque_alias_p (const_tree t)
{
  auto any_lambda_targ_p = [] (tree args)
    {
      for (tree arg : tree_vec_range (args))
	if (TREE_CODE (arg) == LAMBDA_EXPR)
	  return true;
      return false;
    };

  return (TYPE_P (t)
	  && typedef_variant_p (t)
	  && (any_dependent_type_attributes_p (DECL_ATTRIBUTES (TYPE_NAME (t)))
	      /* Treat a dependent decltype(lambda) alias as opaque so that we
		 don't prematurely strip it when used as a template argument.
		 Otherwise substitution into each occurrence of the (stripped)
		 alias would incorrectly yield a distinct lambda type.  */
	      || (TREE_CODE (t) == DECLTYPE_TYPE
		  && TREE_CODE (DECLTYPE_TYPE_EXPR (t)) == LAMBDA_EXPR
		  && !typedef_variant_p (DECL_ORIGINAL_TYPE (TYPE_NAME (t))))
	      /* Also treat an alias to A<lambda> as opaque so that it doesn't
		 "leak" into a deeper template context which would cause us to
		 over substitute into the lambda.  */
	      /* FIXME These lambda checks don't recognize deeply nested lambda
		 subexpressions, and we can't use walk_tree here because it's
		 slow.  Maybe a tree flag indicating typedef opaqueness?  */
	      || (TYPE_TEMPLATE_INFO (t)
		  && PRIMARY_TEMPLATE_P (TYPE_TI_TEMPLATE (t))
		  && any_lambda_targ_p (INNERMOST_TEMPLATE_ARGS
					(TYPE_TI_ARGS (t))))));
}
```

## 2. 这段代码说了什么（逐句读）

### 2.1 它要解决的问题，与 CWG 2794 是同一个问题

> "Treat a dependent `decltype(lambda)` alias as **opaque** so that we don't
> **prematurely strip it** when used as a template argument. Otherwise substitution
> into each occurrence of the (stripped) alias would **incorrectly yield a distinct
> lambda type**."

**三个关键词**：
- **opaque**：别名不是透明的，保留它自己的身份
- **prematurely strip**：不提前剥掉别名这层"语法糖"
- **incorrectly**：GCC 明确认为「产生不同的 lambda 类型」是**错的**

**这正是 CWG 2794 委员会的立场**：「the first example ought to be well-formed」。
GCC 用 opaque 机制实现了这个立场；clang 没有，于是按 [temp.alias]/2 字面每次做 fresh substitution。

### 2.2 这三个分支各自对应什么形态

| 分支 | 条件 | 对应我的哪个用例 |
|---|---|---|
| 1 | `decltype(lambda)` 作为 typedef 的原始类型 | **`LN<1>` 本身** —— 正是我的主用例 |
| 2 | 别名的模板实参里含 `LAMBDA_EXPR`（`any_lambda_targ_p`） | `A<lambda>` 形态，防止 lambda "泄漏"到更深层 |
| 3 | 有依赖性的类型属性 | 与本问题无关 |

**分支 1 与分支 2 是两套不同的机制**，分别防两种不同的失败：前者防"剥掉后每次替换出新类型"，
后者防"lambda 泄漏进更深的模板上下文被过度替换"。

### 2.3 GCC 自己承认的局限（FIXME）

```c
/* FIXME These lambda checks don't recognize deeply nested lambda
   subexpressions, and we can't use walk_tree here because it's slow.
   Maybe a tree flag indicating typedef opaqueness?  */
```

**这是 GCC 开发者的原话**：这套 lambda 检查**认不出深度嵌套的 lambda 子表达式**，
而他们不能在热路径上用 `walk_tree`（太慢）。他们考虑过用 tree flag 表示 typedef 的 opaque 性。

**这个 FIXME 是一条可测试的预言**：
如果构造一个 lambda 出现在**更深嵌套**位置的别名，GCC 应该和 clang 一样产生不同类型。
**我还没有测** —— 这是下一轮的具体实验，而且它是**从源码读出来的假设**，
不是从行为猜测的，这正是正确的调查方向。

## 3. 两边机制的完整对比

| | GCC | clang |
|---|---|---|
| 别名模板特化的表示 | 保留 typedef 节点，用 `TYPE_ALIAS_TEMPLATE_INFO` 记住它来自哪个别名模板 | **没有专门的 AST 节点**（TypeNodes 75 个里无 alias 类） |
| 类型相等 | `SET_TYPE_STRUCTURAL_EQUALITY` + `structural_comptypes` | 每次替换得到新闭包类型 ⇒ 指针/身份不等 |
| lambda 特判 | `dependent_opaque_alias_p` 的 `any_lambda_targ_p` | **无对应机制** |
| 后果 | `LN<1>` == `LN<1>`，可调用、可定义、报重定义 | `LN<1>` != `LN<1>`，不可调用、不报重定义 |
| 对标准的读法 | 按"ought to be well-formed"实现 | 按 [temp.alias]/2 字面 "fresh substitution" 实现 |

**证据强度说明**：
- GCC 侧：直接读到源码与注释 —— **实测源码**
- clang 侧：确认 TypeNodes 无 alias 节点（构建生成物，75 个） —— **实测**
- clang **无对应机制**：这部分是**推断**（我 grep 不到不等于没有，需要更多确认）

**按诚实边界**：第三行 clang 那格必须标注为推断，不能当实测用。

## 4. 这套源码调查纠正了我此前的哪些说法

| 我此前的说法 | 实际情况 | 性质 |
|---|---|---|
| "clang 静默丢弃了函数定义" | 没有丢弃动作。是参数类型替换后不匹配，从未成功调用过 | **错误，已纠正** |
| "clang 漏检重定义" | clang 认为两个签名不同类型，接受它自己的逻辑自洽 | **错误，已纠正** |
| "两个编译器不一致，所以其中一个错" | 两边都是对标准的不同合法读法，标准本身有 open issue | **错误，已纠正** |
| "症状 2 和 3 是比症状 1 更深的独立缺陷" | 同根因的三个面孔，clang 的诊断 `no known conversion from 'LN<...>' to 'LN<...>'` 已证明 | **错误，已纠正** |
| "GCC 和 clang 行为不同" | 对，但**原因**是 GCC 有专门的 opaque 特判，clang 按字面替换 | 补全，原判断不完整 |

**四个错误有一个共同形状**：我只看行为，不看实现，于是把「观察到的差异」直接当成「缺陷」。
**读源码之后每一个都能定位到具体机制。**

## 5. 可测试的下一步（从源码读出来的，不是猜的）

1. **验证 GCC 的 FIXME**：构造 lambda 出现在更深嵌套位置的别名，
   检验 GCC 是否真的与 clang 趋同。这是 GCC 开发者自己声明的局限。
2. **找到 clang 是否有过类似的特判**：查 clang 的 `SubstType` / `TransformType` 里对
   `DecltypeType` + `LambdaExpr` 的处理，确认"没有对应机制"这个推断。
3. **查 git 历史**：GCC 的 `dependent_opaque_alias_p` 是哪个 commit 加的、为什么加。
   这需要 **git 全历史 clone**（进行中）—— 这正是「no binary is useful」的具体含义：
   版本矩阵只能告诉我"哪个版本不同"，git log 才能告诉我"为什么变、按谁的要求变"。
4. **向 CWG 2794 提交实测数据**：GCC 的 opaque 机制 + clang 的无节点，是 Issue 里没有的实现层证据。

---

## 6. 复现命令

```bash
# GCC 的实现（本地 16.2.0 源码）
sed -n '6875,6910p' /mnt/sda1/gccdev/gcc-16.2.0/gcc/cp/pt.cc

# 调用点：别名模板实例化
sed -n '23842,23880p' /mnt/sda1/gccdev/gcc-16.2.0/gcc/cp/pt.cc

# clang 的 AST 节点清单（构建产物，75 个，无 alias）
grep -oP 'TYPE\(\K\w+' \
  /mnt/sda1/gccdev/clangdev/build/clang-17.0.6/tools/clang/include/clang/AST/TypeNodes.inc \
  | wc -l
```
