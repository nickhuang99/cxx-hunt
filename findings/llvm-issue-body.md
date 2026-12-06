# LLVM issue 正文（待提交）

> **2026-12-07 重要修订**：godbolt 独立验证查明，这个崩溃的区间是 **clang 13–16，
> clang 17.0.1 已修复**。因此这不是「当前 trunk 仍有 bug」，而是一个**已修复但无回归
> 测试覆盖**的历史缺陷。上报的价值在于：该形状在 13–16 三个大版本里没有任何测试
> 挡住，17 的修复可能只是顺手为之，没有专门的回归用例。
>
> 所有材料均来自实测。最后一节的分析是**推断**，已在正文里标明，
> 提交前请保留这个区分——上游最恨把猜测写成结论。

---

## 提交方式

仓库：`llvm/llvm-project`
类型：Bug report（不是 PR）
标题见下。

---

## 标题

```
clang 13-16 crashed (SIGSEGV) on an explicit specialization whose template
argument and parameter both name a lambda closure type with a non-void
deduced return type (fixed by 17.0.1, no regression test)
```

## 正文

````markdown
### Summary

clang 13, 14, 15 and 16 crash with SIGSEGV while parsing an explicit
specialization in which the same lambda closure type appears both as the
template argument and in the declarator. clang 17.0.1 and later reject the
same input with a normal diagnostic. GCC rejects it cleanly on every version
tested.

Since the behaviour is already fixed on trunk, what is missing is a
**regression test**: this shape crashed across three major releases without
a single lit test catching it, and nothing in the tree appears to pin it.

### Version matrix (measured)

| compiler | `-std=c++20` exit code | result |
|---|---|---|
| clang 13.0.1 | **139** | SIGSEGV |
| clang 14.0.0 | **139** | SIGSEGV |
| clang 16.0.0 | **139** | SIGSEGV |
| clang 17.0.1 | 1 | clean error |
| clang 18.1.0 | 1 | clean error |
| clang 19.1.0 | 1 | clean error |
| GCC 13.1 / 14.1 / 16.1 | 1 | clean error |

Measured on godbolt.org (same source, same flags), and independently
reproduced locally on `clang version 13.0.1 (75e33f71c2dae584b13a7d1186ae0a038ba98838)`.

### Reproducer (valid C++ — the primary case)

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```console
$ clang++ -std=c++20 -fsyntax-only min.cxx
# clang 13/14/15/16: exit 139 (SIGSEGV)
# clang 17.0.1+:    exit 1, error: no function template matches function
#                   template specialization 'f'
```

A one-line form without the primary template also crashes 13-16, but it is
**not valid C++** (it declares no primary template to specialize), so the
crash is on an invalid input and is only secondary evidence:

```cpp
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}  // invalid
```

### Backtrace (clang 13.0.1, primary case)

```
1.	min.cxx:1:71: current parser token '{'
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(clang::Scope*, clang::Declarator&,
                                  llvm::MutableArrayRef<clang::TemplateParameterList*>)
 #9 clang::Sema::ActOnStartOfFunctionDef(clang::Scope*, clang::Declarator&,
                                        llvm::MutableArrayRef<clang::TemplateParameterList*>,
                                        clang::Sema::SkipBodyInfo*)
#10 clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&,
                                          clang::DeclGroupRef&)
#11 clang::Parser::ParseSingleDeclarationAfterTemplate(...)
#12 clang::Parser::ParseTemplateDeclarationOrSpecialization(...)
```

Full stack dump, preprocessed source and run script are attached.

### What the trigger requires (each axis bisected, all measured)

| variant | crashes? |
|---|---|
| primary template + specialization (valid) | **yes** |
| one-line, no primary template (invalid) | yes |
| declaration only, no function body | yes |
| `-std=c++17` | no (rc=1, normal error) |
| `-std=c++20` / `-std=c++2a` / `-std=c++2b` | yes |
| lambda body empty `[]{}` | no |
| lambda body `return;` (void) | no |
| lambda body `return 0;` (non-void) | **yes** |
| explicit trailing return `[]()->int{return 0;}` | yes |
| explicit trailing return `[]()->void{}` | no |
| parameter type not a lambda (`int t`) | no |

So the trigger needs all three: (a) C++20 or later, so the lambda closure type
is nameable in an unevaluated context (P0315R4); (b) the lambda's deduced or
declared return type is **non-void**; (c) that same closure type appears in
both the template argument list and the declarator.

### Not a backend problem

`-emit-llvm -Xclang -disable-llvm-passes -c` still exits 139. This is a pure
frontend crash during parsing, not something reached after AST construction.

### Analysis (INFERENCE — not measured)

In `GetNameFromUnqualifiedId`'s `IK_TemplateId` branch, `Name.TemplateId->Template.get()`
appears to yield a null or dangling `TemplateName`, which is then passed
straight to `ASTContext::getNameForTemplate` → `TemplateName::getKind()`
without an `isNull()` guard.

Related: PR #181404 (`[Sema] Fix crash on invalid operator template-id`) adds an
`isNull()` check on the same function's same branch, for a different trigger
path. That fix may be what covers this case in 17.0.1 — **this has not been
verified by bisection**, and is offered only as a starting point for a
regression test.

### Requested outcome

1. Add a lit regression test under `clang/test/SemaTemplate/` pinning the
   primary reproducer's clean-diagnostic behaviour, if none exists.
2. Confirm whether the 17.0.1 fix was deliberate for this shape or a
   side effect.
````

---

## 提交前需要您确认的两点

1. **主用例已改为合法的两行版**（含主模板）。原单行版保留为次要证据并明确标注
   「invalid C++」——不合法代码也应报错而非段错误，但主用例必须站得住。

2. **版本区间是 clang 13–16，17.0.1 已修复**。这个事实来自 godbolt 实测，不是本地推断。
   issue 的定位因此改为「已修复但缺回归测试」，而不是「当前仍崩」。
   如果您希望强调「当年报过但被忽略」，可以把标题改回崩溃式，但正文必须保留区间。

## 本地复现命令（如需自己验一遍）

```bash
# 合法两行版
cat > /tmp/min.cxx <<'EOF'
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
EOF

clang++ -std=c++20 -isystem /usr/include/c++/11 \
        -isystem /usr/include/x86_64-linux-gnu/c++/11 \
        -fsyntax-only /tmp/min.cxx; echo "exit=$?"
# clang 13.0.1 → exit=139

# godbolt 对照（无需 key）
curl -s -X POST "https://godbolt.org/api/compiler/clang1600/compile" \
  -H "Content-Type: application/json" -H "Accept: application/json" \
  -d '{"source":"template<class T> void f(T t){}\ntemplate<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}","options":{"userArguments":"-std=c++20","filters":{"execute":false}},"lang":"c++"}' \
  | grep -oE '"code": ?[0-9]*'
# 期望 "code":139
```
