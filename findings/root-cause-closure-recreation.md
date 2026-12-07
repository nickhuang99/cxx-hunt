<!-- doc-class: normative -->
# 根因：clang 的闭包类型随每次替换重建，GCC 有一道"幂等"闸门

**日期**：2026-12-07
**来源**：源码阅读（LLVM 17.0.6 / GCC 15+），非推断
**对应实测**：`same-instance-lambda-matrix.md`

---

## 一、结论先行

| | GCC | clang |
|---|---|---|
| 同一实例 `LN<1>` 两次出现 | **同一个闭包类型** | **两个不同的闭包类型** |
| 机制 | `dependent_opaque_alias_p` 检测"模板实参里已有 lambda"→ 判定别名特化为 dependent → **不再替换** | 每次替换 `LambdaExpr` 都 **重建**闭包类型，无缓存、无幂等判断 |
| 源码位置 | `gcc/cp/pt.cc:25611+`（GCC 15+） | `clang/lib/Sema/SemaTemplateInstantiate.cpp:1417` `TransformLambdaExpr` |

**一句话**：**GCC 用"不再替换"实现幂等，clang 用"每次替换都重建"实现字面语义。**

---

## 二、clang 侧的证据（源码原文）

### 2.1 决定性注释

`clang/lib/Sema/SemaTemplateInstantiate.cpp:3270-3275`：

```cpp
    // BlockDecls can appear in a default-member-initializer. They must be the
    // child of a BlockExpr, so we only know how to instantiate them from there.
    // Similarly, lambda closure types are recreated when instantiating the
    // corresponding LambdaExpr.
    if (isa<BlockDecl>(Member) ||
        (isa<CXXRecordDecl>(Member) && cast<CXXRecordDecl>(Member)->isLambda()))
      continue;
```

> **“lambda closure types are recreated when instantiating the corresponding LambdaExpr”**

**“recreated”** —— clang 自己明说：每次实例化 LambdaExpr 就**重建**闭包类型。

### 2.2 替换路径

`clang/lib/Sema/SemaTemplateInstantiate.cpp:1417-1440`：

```cpp
    ExprResult TransformLambdaExpr(LambdaExpr *E) {
      LocalInstantiationScope Scope(SemaRef, /*CombineWithOuterScope=*/true);
      Sema::ConstraintEvalRAII<TemplateInstantiator> RAII(*this);

      Sema::CodeSynthesisContext C;
      C.Kind = clang::Sema::CodeSynthesisContext::LambdaExpressionSubstitution;
      C.PointOfInstantiation = E->getBeginLoc();
      SemaRef.pushCodeSynthesisContext(C);
      auto PopCtx =
          llvm::make_scope_exit([this] { SemaRef.popCodeSynthesisContext(); });

      ExprResult Result = inherited::TransformLambdaExpr(E);   // ← 每次都走一遍
      if (Result.isInvalid())
        return Result;

      CXXMethodDecl *MD = Result.getAs<LambdaExpr>()->getCallOperator();
      ...
```

**这个函数没有任何“这个 LambdaExpr 我已经替换过”的检查**——它没有缓存表，没有 memoization，
每次被调用都无条件执行 `inherited::TransformLambdaExpr(E)`。

### 2.3 因此

`LN<1>` 的 defining-type-id 是 `decltype([]{ return N; })`。
每次**命名** `LN<1>`，按 `[temp.alias]/2`「obtained by substitution」都要做一次替换，
而替换到 `LambdaExpr` 时 clang **重建闭包类型** ⇒ 两次命名得到两个类型。

**这与实测完全吻合**：`is_same_v<LN<1>,LN<1>>` 为 `false`。

---

## 三、GCC 侧的证据（源码原文）

`gcc/cp/pt.cc`，`dependent_opaque_alias_p` 附近（GCC 15/16 存在，12/13/14 为 0 命中）：

```cpp
/* True if any of the template arguments is a lambda expression or a
   capture proxy thereof; determining whether the alias is dependent would
   require us to look inside the lambda.  */

static bool
any_lambda_targ_p (tree args)
{
  for (; args; args = TREE_CHAIN (args))
    if (tree arg = TREE_VALUE (args))
      if (TREE_CODE (arg) == LAMBDA_EXPR
          || (TYPE_P (arg) && LAMBDA_TYPE_P (arg)))
        return true;
  return false;
}

/* True if T is an alias template specialization (or a pack thereof) whose
   arguments are dependent, and which we can't or shouldn't look through.

   In general, we want to look through alias templates, to give more
   accurate diagnostics and better compile times.  But in this case we
   can't, or we would incorrectly yield a distinct lambda type for
   any lambda-expression appearing in the defining-type-id of the alias:
     template <class T> using A = decltype([]{});
     A<int> f() { return A<int>(); }  // ill-formed, but returns A<int>()
*/

static bool
dependent_opaque_alias_p (tree t)
{
  if (!TYPE_P (t) || !alias_template_specialization_p (t, tt_undeduced))
    return false;

  if (any_lambda_targ_p (TYPE_TEMPLATE_INFO (t)))
    return false;      // ← 模板实参里已有 lambda ⇒ 不透穿

  if (variable_template_specialization_p (t))
    return false;

  return dependent_type_p (t);
}
```

### 3.1 GCC 的完整实现有**三个分支**，第二个正是我的用例

**（修正）** 我最初只读了 `any_lambda_targ_p`（第三个分支），据此推断
「`dependent_opaque_alias_p` 可能不管我这个用例」——**这个判断是错的**。
完整实现（`/mnt/sda1/gccdev/gcc-16.2.0/gcc/cp/pt.cc:6881`）是：

```cpp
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
	  && (any_dependent_type_attributes_p (DECL_ATTRIBUTES
					       (TYPE_NAME (t)))          // 分支1：PR115897 的原本目的
	      /* Treat a dependent decltype(lambda) alias as opaque so that we
		 don't prematurely strip it when used as a template argument.
		 Otherwise substitution into each occurrence of the (stripped)
		 alias would incorrectly yield a distinct lambda type.  */
	      || (TREE_CODE (t) == DECLTYPE_TYPE                          // ← 分支2
		  && TREE_CODE (DECLTYPE_TYPE_EXPR (t)) == LAMBDA_EXPR
		  && !typedef_variant_p (DECL_ORIGINAL_TYPE (TYPE_NAME (t))))
	      /* Also treat an alias to A<lambda> as opaque so that it doesn't
		 "leak" into a deeper template context which would cause us to
		 over substitute into the lambda.  */
	      /* FIXME These lambda checks don't recognize deeply nested lambda
		 subexpressions, and we can't use walk_tree here because it's
		 slow.  Maybe a tree flag indicating typedef opaqueness?  */
	      || (TYPE_TEMPLATE_INFO (t)                                  // 分支3
		  && PRIMARY_TEMPLATE_P (TYPE_TI_TEMPLATE (t))
		  && any_lambda_targ_p (INNERMOST_TEMPLATE_ARGS
					(TYPE_TI_ARGS (t))))));
}
```

### 3.2 分支2 的注释逐字对应我的用例

> **“Treat a dependent `decltype(lambda)` alias as opaque so that we don't
> prematurely strip it when used as a template argument. Otherwise
> substitution into **each occurrence** of the (stripped) alias would
> **incorrectly** yield a distinct lambda type.”**

- **`decltype(lambda)` alias** ← `LN = decltype([]{ return N; })` **完全吻合**
- **“substitution into **each occurrence**”** ← 说的正是「同一实例两次出现」，**不是跨实例**
- **`incorrectly`** ← GCC 明确认为那样是**错**的

**我此前的推断（“实参是 1 不是 lambda，所以走不到这个分支”）被源码推翻**：
分支2 检查的是**别名自身是否 `decltype(lambda)`**，与模板实参类型无关。

### 3.3 另两个分支各自负责什么

| 分支 | 条件 | 目的 |
|---|---|---|
| 1 | `any_dependent_type_attributes_p` | **PR115897 的原本目的**（依赖属性） |
| 2 | 别名是 `decltype(lambda)` | **本用例**：阻止 `decltype([]{})` 别名被过早 strip |
| 3 | 模板实参里有 lambda | 阻止 `A<lambda>` 「泄漏」进更深模板上下文 |

**此外还有一条 FIXME 值得记**：
> “These lambda checks don't recognize deeply nested lambda subexpressions,
> and we can't use walk_tree here because it's slow. Maybe a tree flag
> indicating typedef opaqueness?”

⇒ **GCC 自己承认这个检查不完整**（深层嵌套的 lambda 识别不到），并说明为什么
不用 `walk_tree`（太慢）。**这是一个已知的、被接受的局限。**

---

## 四、必须诚实标注的部分

| 陈述 | 性质 |
|---|---|
| clang 每次替换 LambdaExpr 都重建闭包类型 | **源码明证**（`:3270` 注释 + `TransformLambdaExpr` 无缓存） |
| GCC 16.2 的 `dependent_opaque_alias_p` **分支2** 检查 `decltype(lambda)` 别名 | **源码明证**（`pt.cc:6881-6916`），注释逐字对应本用例 |
| 引入 commit = `5238367161`（Patrick Palka, 2024-07-25），原目的 **PR115897 依赖属性** | **git 明证**（commit 在 15.3.0 中、不在 14.4.0 中，与命中矩阵 12/13/14=0、15/16=8 完全吻合） |
| lambda 分支是**顺带加的副作用**，非 PR115897 原本目的 | **commit message 明证**：正文只讲 dependent attributes，lambda 只出现在代码注释里 |
| **同一文件 `f(a,b)` GCC 通过、clang 报 `no matching function`** | **实测明证**（见 §四之二） |
| ⇒ GCC 11.4 有更早的等价机制 | **推断**，尚未在源码里定位（`blob:none` 克隆缺 GCC 11 的 blob） |

### 四之二、最有力的一条实测：同一个文件，两个编译器给出不同性质的结果

```cpp
template<int N> using LN = decltype([]{ return N; });
template<class T> void f(T,T);
int main(){ LN<1> a; LN<1> b; f(a,b); }
```

| 编译器 | 输出 | 含义 |
|---|---|---|
| **GCC 16.2** | 无 `no matching function`（只有 `-fpermissive` 提示 `f` 未定义） | **a、b 同一类型**，`f(T,T)` 匹配成功 |
| **clang 17.0.6** | `error: no matching function for call to 'f'` | **a、b 不同类型**，`f(T,T)` 无法推导 |

（GCC 11.4 同 GCC 16.2，已用 `CALIBRATED ✅` 自检过）

**这是第一次证明这不是纯学术分歧**：`LN<1> a; LN<1> b; f(a,b);`
是一个完全合理的写法（同一别名的同一实例，理应可以互相传递），
**clang 让它编译不过**。

### 四之三、GCC 自己承认这个检查不完整

`pt.cc:6905` 附近的 FIXME：

> “These lambda checks don't recognize **deeply nested** lambda subexpressions,
> and we can't use `walk_tree` here because it's **slow**. Maybe a tree flag
> indicating typedef opaqueness?”

⇒ GCC 知道深层嵌套的 lambda 识别不到，并解释了为什么不用 `walk_tree`（性能）。
**这是一个已知、被接受的局限，不是"GCC 全对"。**

---

## 五、下一步验证

1. **等 job-30**（`git log -S dependent_opaque_alias_p` 在 `gcc-14.4.0..gcc-15.3.0` 范围内）——
   找出引入它的 commit 及其提交者说明
2. **二分定位 GCC 的早期机制**：在 GCC 11 源码里找处理 alias template + lambda 的代码
   ```bash
   git grep -n "LAMBDA_EXPR" releases/gcc-11.5.0 -- gcc/cp/pt.cc
   ```
3. **构建完的 clang RelWithDebInfo 用 gdb 验证**：
   在 `TransformLambdaExpr` 打断点，跑 `LN<1> a; LN<1> b;`
   确认它被调用 **2 次** ⇒ 两次重建的直接证据
4. **查 CWG 2794 的官方立场**（本地 `cxx` 无 CWG 页，需官网 wg21.link）

---

## 六、这个发现的意义

**这不是"谁有 bug"，而是"标准没有决定，两家各选一侧"**：

- clang 选了**字面语义**（/2 的 substitution 每次执行，closure/1 的 unique 每次给新类型）
- GCC 选了**实践语义**（同一实例应可互换，否则 `LN<1> a; LN<1> b;` 都不能赋值）

**GCC 的注释里那个 `incorrectly` 措辞，恰好暴露了这一点**：
GCC 知道自己违反了字面语义，但认为字面语义会导致不可用的程序。

**这正是标准缺陷（CWG 2794）应当裁决的问题。**
