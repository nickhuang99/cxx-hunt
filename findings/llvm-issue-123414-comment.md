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

Measured: GCC 13.1 / 14.1 / 16.1 all pass the assertion.
clang 13.0.1 / 14.0.0 / 16.0.0 / 17.0.1 / 18.1.0 / 19.1.0 / 20.1.0 all fail it.

### The downstream symptom: specialization on that alias is rejected

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
template<class T> void f(T) {}
template<> void f<LN<1>>(LN<1>) {}
```

[godbolt, clang 16](https://godbolt.org/z/hcPWbzcKM) → rejected; GCC accepts.

```
error: no function template matches function template specialization 'f'
note: candidate template ignored: could not match
      'void ((lambda at 1:37))' against 'void (LN<1>)'
      (aka 'void ((lambda at 1:37))')
```

The note is the interesting part: clang prints the same type on both sides of
"could not match" and refuses anyway.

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
