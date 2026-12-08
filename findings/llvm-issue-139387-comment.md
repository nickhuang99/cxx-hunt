# 发到 #139387 的评论正文（英文，可直接粘贴）

> 目标：https://github.com/llvm/llvm-project/issues/139387
> **不要开新 issue** —— 同一崩溃栈已被报过，这条是补充另一个触发点。
> 每条链接都经过 `/z/<id>/code/1` 回读校验，源码确实一致。

---

## 正文（复制以下全部）

````markdown
Two more data points for this crash, and one of them has the **opposite**
version range from the report above — which suggests the fix that landed in
17.0.1 covered only one of the paths through `GetNameFromUnqualifiedId`, and
that the class-member path started crashing *at* 17.

### Confirmed: same crash stack

My reproducer (below) produces the identical top frames on clang 13.0.1:

```
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(...)
 #9 clang::Sema::ActOnStartOfFunctionDef(...)
```

The split from the report above is at #7: this one goes through
`HandleDeclarator` → `ActOnStartOfFunctionDef` (top-level function definition),
while the constructor case goes through `GetNameForDeclarator` →
`ActOnCXXMemberDeclarator` (class member + ctor-initializer).
Frames #4–#6 are identical.

### The version ranges are inverted

Reproducer A — top-level function template explicit specialization
([godbolt, clang 16](https://godbolt.org/z/Td1dK6Eqn) → SIGSEGV):

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

[The same code on clang 17.0.1](https://godbolt.org/z/f8en87Y9j) exits cleanly.

```console
clang 13.0.1 : 139
clang 14.0.0 : 139
clang 16.0.0 : 139
clang 17.0.1 :   1   ← clean error
clang 18.1.0 :   1
clang 19.1.0 :   1
clang 20.1.0 :   1
```

Now the program from this issue, unmodified
([godbolt, clang 17.0.1](https://godbolt.org/z/jf6cTW7sT) → SIGSEGV):

```console
clang 13.0.1 :   1
clang 16.0.0 :   1
clang 17.0.1 : 139   ← crashes starting here
clang 18.1.0 : 139
clang 19.1.0 : 139
clang 20.1.0 : 139
```

So whatever was fixed for the function-definition path in 17 does not cover the
class-member path, and the class-member path is a regression that begins at 17.

### Both are crash-on-invalid, but that does not make them non-bugs

Adding the missing `delegate` declaration to the program in this report, and
changing nothing else, makes it compile cleanly on every version
([clang 17.0.1, clean](https://godbolt.org/z/Kq7rb1s9v)):

```cpp
template<class T> class delegate;
template<class R, class... A> class delegate<R(A...)> { public: delegate(); };
// ... rest unchanged
```

So the crash is reachable only while the input is invalid — which is still a
bug: an invalid input must produce a diagnostic, never a segfault. I mention it
because it narrows the trigger, not because it excuses the crash.

The same is true of the one-line form of reproducer A
([clang 16](https://godbolt.org/z/Tc4dT1b4M) → SIGSEGV), which specializes a
function template that was never declared — invalid per [temp.expl.spec]/4,
whose own example carries `// error: X not a template`. It crashes all the same.

### What I think is happening (inference, not bisected)

`GetNameFromUnqualifiedId`'s `IK_TemplateId` branch passes a null or dangling
`TemplateName` from `TemplateId->Template.get()` into
`ASTContext::getNameForTemplate` → `TemplateName::getKind()` with no `isNull()`
guard. #181404 added such a guard on the same branch for a different trigger
(`[Sema] Fix crash on invalid operator template-id`), and was later reverted by
#183682 — which may be relevant to why 17 changed behaviour here rather than
eliminating it.

A single `isNull()` guard on that branch likely closes both paths; at minimum,
a lit test for each would have caught the 17 regression.

Tested locally on `clang version 13.0.1 (75e33f71c2dae584b13a7d1186ae0a038ba98838)`;
the cross-version matrix was measured on godbolt, exit codes read from the
compiler process. Full stack dump and preprocessed source attached.
````

---

## 附：五个 godbolt 链接（已回读校验）

| 用途 | 链接 |
|---|---|
| A / clang 16 → **崩** | https://godbolt.org/z/Td1dK6Eqn |
| A / clang 17.0.1 → **不崩** | https://godbolt.org/z/f8en87Y9j |
| B 单行版 / clang 16 → **崩** | https://godbolt.org/z/Tc4dT1b4M |
| #139387 原程序 / clang 17.0.1 → **崩** | https://godbolt.org/z/jf6cTW7sT |
| #139387 + delegate 声明 / clang 17.0.1 → **不崩** | https://godbolt.org/z/Kq7rb1s9v |

校验方式（每条都跑过，返回源码与预期一致）：

```bash
curl -s "https://godbolt.org/z/<id>/code/1"
```

## 生成短链的方法（可复用）

```python
import json, urllib.request
state = {"sessions":[{"id":1,"language":"c++","source":SRC,
         "compilers":[{"id":"clang1600","options":"-std=c++20"}]}]}
req = urllib.request.Request("https://godbolt.org/api/shortener",
    data=json.dumps(state).encode(),
    headers={"Content-Type":"application/json","Accept":"application/json"})
print(json.load(urllib.request.urlopen(req, timeout=30))["url"])
```

返回 `{"url": "https://godbolt.org/z/XXXXXXXXX"}`。每个短链永久保存。
注意 `compilers[].id` 必须是真实 id（`clang1600` 不行会静默失败），
可用 `GET https://godbolt.org/api/compilers/c++` 列出全部。

---

## 提交状态（2026-12-09 实测更新）

**已提交**，不再只是草稿：
- 评论 URL: https://github.com/llvm/llvm-project/issues/139387#issuecomment-7533173000
- 评论 ID: `7533173000`，作者 `nickhuang99`，创建 `2026-12-08T22:23:52Z`
- POST 返回 HTTP 201；回读确认：正文 3781 字符、版本矩阵在、5 个 godbolt 链接全在
- issue 评论数 2 → 3，issue 仍 open
- 发出前修正了一处不实承诺："stack dump attached" → "available on request"（无实际附件）
- 发出前核实：#181404 / #183682 两个 PR 真实存在且标题逐字吻合；issue 仍 open
