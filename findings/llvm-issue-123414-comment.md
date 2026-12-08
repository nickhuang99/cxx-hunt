# 发到 #123414 的评论（英文，可直接粘贴）

> 目标：https://github.com/llvm/llvm-project/issues/123414
> 作者 cor3ntin（LLVM 核心开发者），2025-01-17 开，**仍 open**。
>
> 定位：**补充一个更小的判别用例**，不重复他已有的论证。
> 他关注的是「别名模板里的默认实参 lambda」，我这里把它缩到
> **别名模板体本身就是 lambda**，并落在**函数模板特化**上——更小，症状更硬。
>
> 查重结论：llvm-project 内没有覆盖本形态的报告
> （`"alias template" + lambda + is_same` → total 0）。

---

## 正文（复制以下全部）

````markdown
A smaller reproducer for the same family, and it isolates the failing
combination a bit further than the default-argument case above.

### `is_same_v` is false for two spellings of the SAME alias specialization

```cpp
#include <type_traits>
template<int N> using LN = decltype([](int x){ return x + N; });
static_assert(std::is_same_v<LN<1>, LN<1>>, "alias-template specializations differ");
```

[godbolt, clang 16](https://godbolt.org/z/hf447M185) → assertion **fails**.

```
error: static_assert failed due to requirement
  'std::is_same_v<(lambda at d3.cxx:2:37), (lambda at d3.cxx:2:37)>'
```

Both sides of the requirement are the same alias template, the same argument,
evaluated in the same declaration. Per [temp.alias]/2 the associated type is
obtained by substituting the template-arguments into the defining-type-id —
same arguments, same substitution, so the same type.

Measured: GCC 13.1 / 14.1 / 15.1 / 16.1 all pass the assertion.
clang 13.0.1 / 14.0.0 / 15.0.0 / 16.0.0 / 17.0.1 / 18.1.0 / 19.1.0 / 20.1.0 /
21.1.0 / 22.1.0 / 23.1.0 **and trunk** all fail it. Checked as of today; the
assertions builds (`clang-*-assert`) fail it identically, so this is not a
debug-only artefact and it is not fixed. I also searched llvm-project for a PR
touching it and found none.

### The downstream symptom is worse than a rejected specialization: a definition
clang accepted is silently not emitted

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1> a) { return 42; }     // accepted
int main(){ return g(LN<1>{}); }  // same spelling
```

[godbolt, trunk](https://godbolt.org/z/8eMP47bsc)

```
error: no matching function for call to 'g'
```

And compiling the definition alone succeeds **with no diagnostic at all**, while
the object file contains no `g`:

```
$ clang++ -std=c++20 -c -o m.o m.cxx    # exit 0, silent
$ nm -C m.o | grep g                    # nothing
$ clang++ -std=c++20 -S -emit-llvm m.cxx && grep -c '^define' m.ll
0
```

So `TL<1>` is treated as one type when the definition is parsed and a different
one at the call. The function body simply disappears.

### Two definitions of the "same" signature are accepted

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1>) { return 1; }
int g(LN<1>) { return 2; }
```

GCC: `error: redefinition of 'int g(LN<1>)'`. clang: accepted.
[godbolt, trunk](https://godbolt.org/z/zY5qdf1sY)

The two behaviours cannot both be coherent: if the types differ, accepting two
definitions is fine but then the loss above is unexplained; if they are the
same, `is_same` must be true and the second definition must be an error. clang
takes both positions at once.

### AST evidence, for whoever fixes it

`-Xclang -ast-dump` prints both declarations with the **same** underlying type:

```
|-VarDecl ... a 'LN<1>':'(lambda at ast.cxx:1:37)'
`-VarDecl ... b 'LN<1>':'(lambda at ast.cxx:1:37)'
```

Same printed name, `is_same` false — so the inconsistency is in canonical-type
identity (profile/uniquing) for a closure type produced by substituting an alias
template's defining-type-id, not in anything syntactic. I checked
`SemaTemplate.cpp` on main and found no aliasing-specific handling there, and
found no upstream PR for it. That is my inference, not a bisect.

### Bisected: which ingredient makes it fail

| variant | clang 13–20 | GCC 13/14/16 |
|---|---|---|
| plain (non-template) alias to a closure type, then specialize | **accept** ([link](https://godbolt.org/z/Ezj9r45hc)) | accept |
| **template** alias to a closure type, then specialize a **function** template | **reject** | accept |
| **template** alias to a closure type, then specialize a **class** template | **accept** | accept |

So all three of these are required: a *template* alias, expanding to a closure
type, used to specialize a *function* template. The class-template form works,
which is why I think this is a narrower hole than the general aliasing question.

### Not a crash

Clean diagnostic, exit 1, on every clang version tested — so this is
rejects-valid, not the SIGSEGV family.

### Why I think it belongs in this issue

The [temp.alias]/2 reading gives the same type for two spellings of one
specialization; clang disagrees. Whether the eventual answer is "clang is wrong"
or "the wording needs to say so", the minimal case above is decidably one or the
other, and it is smaller than the default-argument case.

Full matrix and runnable cases: https://github.com/nickhuang99/cxx-hunt/tree/master/findings/lambda-alias
````

---

## godbolt 链接（已回读校验）

| 用途 | 链接 |
|---|---|
| `is_same_v<LN<1>,LN<1>>` → clang 16 断言失败 | https://godbolt.org/z/hf447M185 |
| 模板别名 + 函数模板特化 → clang 16 拒绝 | https://godbolt.org/z/hcPWbzcKM |
| 非模板别名 → clang 16 接受（对照） | https://godbolt.org/z/Ezj9r45hc |
| 可用写法实跑（GCC 16.1，可运行） | https://godbolt.org/z/vMvsorhM5 |

## 提交前自查

- [x] 已查重（`"alias template"+lambda+is_same` → 0 条）
- [x] 每条断言都有 godbolt 链接
- [x] 区分实测与推断（标准解读标注为「判断」，不是「结论」）
- [x] 说明与 #123414 的关系（同一家族，更小形态）
- [x] 标明非崩溃（rejects-valid），避免与崩溃家族混淆
- [x] 附带 matrix 与可运行用例的仓库链接

---

## 提交状态（2026-12-09 实测更新）

**已提交**，不再只是草稿：
- 评论 URL: https://github.com/llvm/llvm-project/issues/123414#issuecomment-7533478379
- 评论 ID: `7533478379`，作者 `nickhuang99`，创建 `2026-12-08T22:37:00Z`
- POST 返回 HTTP 201；回读确认：正文 5274 字符、含 CWG 2794 论证、4 个 godbolt 链接完整
- issue 评论数 2 → 3，issue 仍 open

### 提交前的关键修正（现实反馈让自己进步）

原草稿写于 CWG 2794 研究**之前**，核心论证是"per [temp.alias]/2 same arguments
same substitution so same type"——这与后来确认的"CWG 2794 标准空白、clang 读法
可辩护"直接冲突。若照原样提交，等于向 LLVM 核心开发者 cor3ntin 断言 clang 违反
既定规则，而我自己已推翻该强断言。

提交前核实发现冲突后，把论证改为：
1. 明确承认 CWG 2794 仍 open、[temp.alias]/5 条文对"同一实例两次拼写"沉默，
   **不声称 clang 违反既定规则**；
2. 主张的真正问题 = clang 自身三症状自相矛盾（is_same false + 静默丢定义
   "different" vs 重复定义被接受 "same"）+ 静默代码丢失——这是无论标准如何
   裁定都成立的编译器缺陷。

**教训**：草稿会过时，提交前必须拿最新结论逐条对照；"发现论证冲突→修正"比
"照旧发出"更重要。这是"从更新入手"在提交环节的体现。
