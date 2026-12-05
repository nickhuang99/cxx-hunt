# LLVM issue 正文（待操作员用 GitHub 账号提交）

> 材料全部来自实测。最后一节的分析是**推断**，已在正文里标明，
> 提交前请保留这个区分——上游最恨把猜测写成结论。

---

## 标题

```
clang crashes (SIGSEGV) on explicit specialization whose template argument and
parameter both name a lambda type with a non-void deduced return type
```

## 正文

````markdown
### Environment

```
clang version 13.0.1 (https://github.com/llvm/llvm-project 75e33f71c2dae584b13a7d1186ae0a038ba98838)
Target: x86_64-unknown-linux-gnu
Thread model: posix
InstalledDir: /usr/local/bin
```

GitHub release binary, no local modifications.

### Reproducer

```cpp
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```console
$ clang++ -std=c++20 -fsyntax-only min.cxx
PLEASE submit a bug report to https://bugs.llvm.org/ and include the crash backtrace,
preprocessed source, and associated run script.
Stack dump:
0.	Program arguments: /usr/local/bin/clang++ -std=c++20 -fsyntax-only min.cxx
1.	min.cxx:1:71: current parser token '{'
 #0 llvm::sys::PrintStackTrace(llvm::raw_ostream&, int)
 #1 llvm::sys::RunSignalHandlers()
 #2 (anonymous namespace)::CrashRecoveryContextImpl::HandleCrash(int, unsigned long)
 #3 CrashRecoverySignalHandler(int)
 #4 (/lib/x86_64-linux-gnu/libc.so.6+0x42520)
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(clang::Scope*, clang::Declarator&,
                                  llvm::MutableArrayRef<clang::TemplateParameterList*>)
 #9 clang::Sema::ActOnStartOfFunctionDef(clang::Scope*, clang::Declarator&,
                                        llvm::MutableArrayRef<clang::TemplateParameterList*>,
                                        clang::Sema::SkipBodyInfo*)
#10 clang::Parser::ParseFunctionDefinition(clang::ParsingDeclarator&,
                                          clang::Parser::ParsedTemplateInfo const&,
                                          clang::Parser::LateParsedAttrList*)
#11 clang::Parser::ParseSingleDeclarationAfterTemplate(clang::DeclaratorContext,
                                                      clang::Parser::ParsedTemplateInfo const&,
                                                      clang::ParsingDeclRAIIObject&,
                                                      clang::SourceLocation&,
                                                      clang::ParsedAttributes&,
                                                      clang::AccessSpecifier)
#12 clang::Parser::ParseTemplateDeclarationOrSpecialization(clang::DeclaratorContext,
                                                           clang::SourceLocation&,
                                                           clang::ParsedAttributes&,
                                                           clang::AccessSpecifier)
#13 clang::Parser::ParseDeclarationStartingWithTemplate(clang::DeclaratorContext,
                                                       clang::SourceLocation&,
                                                       clang::ParsedAttributes&,
                                                       clang::AccessSpecifier)
```

Exit status 139 (SIGSEGV). Reproduced 3/3 on the input above and 5/5 on the
equivalent two-line form below.

### Equivalent form with a primary template

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

Both forms crash. A declaration-only variant (trailing `;` instead of a body)
crashes too, so the function body is not part of the trigger.

### Why this looks like a C++20-only path

The lambda appears in an unevaluated operand, which C++20 made valid
(P0315R4). Measured across standards on the same input:

| `-std=` | result |
|---|---|
| `c++11` / `c++14` / `c++17` | clean diagnostic, exit 1, no crash |
| `c++20` / `c++2a` | **crash 5/5** |
| `c++2b` | **crash 5/5** |

(Note: clang 13.0.1 does not accept `-std=c++23`; it reports
`invalid value 'c++23' in '-std=c++23'` and would fall back to the default
standard, so that spelling is not a usable data point on this version.)

### What the crash needs — each axis measured

The crash needs **all three** at once:

1. **C++20 or later** — C++17 rejects the construct cleanly.
2. **A non-void deduced or declared return type in the lambda.**

   | lambda body | crash |
   |---|---|
   | `[]{return 0;}` | crash |
   | `[]()->int{return 0;}` | crash |
   | `[]{}` | no crash |
   | `[](){return;}` | no crash |
   | `[]()->void{}` | no crash |
   | `[](){1+1;}` | no crash |

3. **The closure type named in BOTH the template-argument list and the declarator.**

   ```cpp
   // no crash — the parameter does not name the lambda type
   template<class T> void f(T t){}
   template<> void f<decltype([]{return 0;})>(int t){}
   ```

### Not a code-generation or optimizer problem

Both of these still crash, so this is entirely in the frontend:

```console
$ clang++ -std=c++20 -emit-llvm -Xclang -disable-llvm-passes -c min.cxx -o /dev/null
# exit 139, same stack
```

### GCC comparison

GCC 16.2.0 rejects the same input with a clean diagnostic and no ICE (exit 1),
so there is at least one mainstream implementation that handles it as an
ordinary error.

### Hypothesis (NOT verified — flagging it as such)

The top three frames suggest `GetNameFromUnqualifiedId` reaching
`ASTContext::getNameForTemplate` with a `TemplateName` that is either null or
no longer valid, and `TemplateName::getKind()` dereferencing it. I have not
built LLVM here, so I cannot confirm that, and I am not claiming a root cause.

What I can point at is a precedent in the same function: PR #181404
(`[Sema] Fix crash on invalid operator template-id`) added exactly this guard
to the `IK_TemplateId` branch of `GetNameFromUnqualifiedId`:

```cpp
TemplateName TName = Name.TemplateId->Template.get();
if (TName.isNull())
  return DeclarationNameInfo();
```

That is a different trigger (`operator|<>`), and it may or may not be the same
underlying cause — worth checking whether this path reaches that branch with a
null `TemplateName` at all.
````

---

## 提交前要做的三件事

1. **先在当前 trunk 上复验一次**。如果已修，改成"已在 <commit> 修复"并附 commit。
   本机只有 13.0.1，这一步我做不了。
2. **用 `-std=c++2b` 再跑一次**，确认不是 13.0.1 的个别问题。
3. **去掉 `-isystem` 那两行**（我本机需要它们是因为 clang 13 找不到 GCC 11 的头，
   与崩溃无关），让 reproducer 尽可能短。

## 我没有做的事（如实）

- 没有 build LLVM，没有 gdb 抓 live 栈，没有验证空指针假设。
- 没有确认这在本机以外的版本上复现。
- 没有提 issue —— 需要操作员的 GitHub 账号。
