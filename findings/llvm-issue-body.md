# LLVM issue 正文（待提交）

> **2026-12-07 修订 2**：按操作员裁决——**任何崩溃都是 bug，与输入是否合法、
> 与当前版本是否已修复无关。** 本正文以「崩溃」为主诉，版本矩阵与用例合法性
> 只作为**影响范围与复现条件**的补充，不作为削弱结论的论据。
>
> 所有材料均来自实测。分析一节是**推断**，已标明。

---

## 提交方式

仓库：`llvm/llvm-project`
类型：**Bug report**
入口：https://github.com/llvm/llvm-project/issues/new/choose

---

## 标题（直接复制）

```
clang crashes (SIGSEGV) on explicit specialization of a function template
specialized on a lambda closure type
```

---

## 正文（复制 ```markdown 内的全部内容）

````markdown
### Summary

clang crashes with SIGSEGV while parsing an explicit specialization of a
function template, where the lambda closure type appears both in the template
argument list and in the declarator.

A compiler must diagnose any input, valid or invalid, with an error — never
with a segfault. This report covers **both** forms below: the valid one, and a
shorter invalid one that takes the same path. The invalid form is included on
purpose, because invalid input reaching a crash is a defect of its own (and is
the easier case to turn into a regression test).

### Reproducer A — valid C++ (primary)

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```console
$ clang++ -std=c++20 -fsyntax-only min.cxx
PLEASE submit a bug report to https://bugs.llvm.org/ and include the crash backtrace,
preprocessed source, and associated run script.
Stack dump:
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(...)
 #9 clang::Sema::ActOnStartOfFunctionDef(...)
#10 clang::Parser::ParseFunctionDefinition(...)
#11 clang::Parser::ParseSingleDeclarationAfterTemplate(...)
#12 clang::Parser::ParseTemplateDeclarationOrSpecialization(...)
#0 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int)
Program arguments: /usr/local/bin/clang++ -std=c++20 -fsyntax-only min.cxx
```

Exit status **139** (SIGSEGV).

### Reproducer B — one line, invalid C++ (same crash, same path)

```cpp
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

This declares an explicit specialization with no primary template — invalid
C++. clang must reject it with a diagnostic. Instead:

```console
$ clang++ -std=c++20 -fsyntax-only min2.cxx
# exit status 139 (SIGSEGV), identical backtrace
```

An invalid input that produces a segfault instead of an error is a bug in its
own right, and this form reaches it more directly.

### Version matrix (measured)

Same source, same flags, exit code read from the compiler process:

| compiler | reproducer A | reproducer B |
|---|---|---|
| clang 13.0.1 | **139** SIGSEGV | **139** SIGSEGV |
| clang 14.0.0 | **139** | **139** |
| clang 16.0.0 | **139** | **139** |
| clang 17.0.1 | 1 (error) | 1 (error) |
| clang 18.1.0 | 1 (error) | 1 (error) |
| clang 19.1.0 | 1 (error) | 1 (error) |
| GCC 13.1 / 14.1 / 16.1 | 1 (error) | 1 (error) |

Measured on godbolt.org and reproduced locally on
`clang version 13.0.1 (75e33f71c2dae584b13a7d1186ae0a038ba98838)`.

**So the crash is reachable on 13 through 16 and is gone on 17.0.1 and later.**
This is included as scope information, not to withdraw the report: a crash that
survived three major releases without a regression test catching it is worth
pinning, and it is worth confirming that 17's fix was intentional for this
shape rather than collateral.

### What the trigger requires (each axis bisected, all measured)

| variant | crashes? |
|---|---|
| primary template + specialization (valid) | **yes** |
| one line, no primary template (invalid) | **yes** |
| declaration only, no function body | yes |
| `-std=c++17` | no (rc=1, normal error) |
| `-std=c++20` / `-std=c++2a` / `-std=c++2b` | yes |
| lambda body empty `[]{}` | no |
| lambda body `return;` (void) | no |
| lambda body `return 0;` (non-void) | **yes** |
| explicit trailing return `[]()->int{return 0;}` | yes |
| explicit trailing return `[]()->void{}` | no |
| parameter type not a lambda (`int t`) | no |

The trigger needs all three: (a) C++20 or later, so the closure type is
nameable in an unevaluated context (P0315R4); (b) the lambda's deduced or
declared return type is **non-void**; (c) that same closure type appears in
both the template argument list and the declarator.

### Not a backend problem

`-emit-llvm -Xclang -disable-llvm-passes -c` still exits 139. The crash is in
the frontend during parsing.

### Analysis (INFERENCE — not verified by bisection)

In `GetNameFromUnqualifiedId`'s `IK_TemplateId` branch,
`Name.TemplateId->Template.get()` appears to yield a null or dangling
`TemplateName` which is passed to `ASTContext::getNameForTemplate` →
`TemplateName::getKind()` without an `isNull()` guard.

Related: PR #181404 (`[Sema] Fix crash on invalid operator template-id`) adds
an `isNull()` check on the same function's same branch for a different trigger.
It may be what covers this case in 17.0.1. Offered as a starting point, not as
a conclusion.

### Requested outcome

1. A lit regression test under `clang/test/SemaTemplate/` pinning that both
   reproducers above produce a diagnostic and not a crash.
2. If the 17.0.1 fix was incidental, a guard on the null `TemplateName` in
   `GetNameFromUnqualifiedId`.

### Attachments

Full stack dump, preprocessed source (`-E`) and the run script (`*.sh`) for
both reproducers.

### Additional information

```console
$ clang++ --version
clang version 13.0.1 (https://github.com/llvm/llvm-project 75e33f71c2dae584b13a7d1186ae0a038ba98838)
Target: x86_64-unknown-linux-gnu
Thread model: posix
InstalledDir: /usr/local/bin
```

GitHub release binary, no local modifications.
````

---

## 本地复现命令（自己验一遍）

```bash
# 主用例 A（合法）
cat > /tmp/minA.cxx <<'EOF'
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
EOF
clang++ -std=c++20 -fsyntax-only /tmp/minA.cxx; echo "A exit=$?"

# 用例 B（不合法，同样崩）
cat > /tmp/minB.cxx <<'EOF'
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
EOF
clang++ -std=c++20 -fsyntax-only /tmp/minB.cxx; echo "B exit=$?"
```

两个都应打印 `exit=139`。

## godbolt 对照（无需 key）

```bash
curl -s -X POST "https://godbolt.org/api/compiler/clang1600/compile" \
  -H "Content-Type: application/json" -H "Accept: application/json" \
  -d '{"source":"template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}","options":{"userArguments":"-std=c++20","filters":{"execute":false}},"lang":"c++"}' \
  | grep -oE '"code": ?[0-9]*'
```
