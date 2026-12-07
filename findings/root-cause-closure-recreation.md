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

### 3.1 GCC 的注释自己承认这是一个折中

> **“we can't, or we would **incorrectly** yield a distinct lambda type for any
> lambda-expression appearing in the defining-type-id of the alias”**

- **“incorrectly”** —— GCC 明确认为「每次替换产生新闭包类型」是**不正确**的
- 但它**没有标准条文明文支持这个判断**（见 `same-instance-lambda-matrix.md` 的分析）

### 3.2 GCC 的做法与注释描述的案例**不完全一致**

注释举的例子是：
```cpp
template <class T> using A = decltype([]{});
A<int> f() { return A<int>(); }   // GCC 说这会是 ill-formed
```
**这里 lambda 在 `defining-type-id` 里，模板实参 `int` 不是 lambda。**

但我的用例是：
```cpp
template <int N> using LN = decltype([]{ return N; });
LN<1> a; LN<1> b;    // 模板实参是 1，也不是 lambda
```
**与注释描述的场景不同！** `any_lambda_targ_p` 检查的是**模板实参**，而这里实参是 `1`。

**这说明：** `dependent_opaque_alias_p` 可能**并不负责**我这个用例的行为——
GCC 11.4（无此函数）也已经返回「相同」，说明真正的机制在别处，或者更早就存在。
**这一点仍需实测确认，不能从注释推断。**

---

## 四、必须诚实标注的部分

| 陈述 | 性质 |
|---|---|
| clang 每次替换 LambdaExpr 都重建闭包类型 | **源码明证**（注释 + 函数体无缓存） |
| GCC 15+ 有 `dependent_opaque_alias_p` 且注释称异议是 incorrect | **源码明证** |
| GCC 11.4 无此函数但行为相同 | **实测明证**（`gcc-12.5.0` 起 hits=0，GCC 11.4 判 PASS） |
| ⇒ GCC 的真实机制不是（或不只是）`dependent_opaque_alias_p` | **推断**，待 job-30 的 `git log -S` 结果 |
| 标准在"同一实例两次出现"处沉默 | **条文比对结果**（`[temp.alias]/5` 只言 between instantiations） |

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
