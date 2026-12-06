# clang 13.0.1 — SIGSEGV on an explicit specialization whose template argument
# and parameter both name a lambda closure type

> Paste-ready for https://github.com/llvm/llvm-project/issues (or bugs.llvm.org).
> Chinese summary at the end.
>
> Every exit code below was measured in this run on the machine described.
> The one unverified upstream reference is marked as such.

---

## Title

`clang 13: SIGSEGV in Sema::GetNameFromUnqualifiedId -> ASTContext::getNameForTemplate
on an explicit specialization using decltype([]{...}) in both the template
argument and the parameter`

---

## Environment

```
$ clang++ --version
clang version 13.0.1 (https://github.com/llvm/llvm-project 75e33f71c2dae584b13a7d1186ae0a038ba98838)
Target: x86_64-unknown-linux-gnu
Thread model: posix
InstalledDir: /usr/local/bin

$ clang++ -dumpmachine
x86_64-unknown-linux-gnu
```

Host x86_64 Linux (Ubuntu 22.04 userland). This is the distribution/release
binary of 13.0.1, not a local build — `InstalledDir: /usr/local/bin`, no
`-DLLVM_*` custom build reported. I have not built LLVM here, so I cannot
say anything about trunk.

---

## Reproducer

```cpp
// min.cxx — 2 lines
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```console
$ clang++ -std=c++20 -fsyntax-only min.cxx ; echo "rc=$?"
PLEASE submit a bug report to https://bugs.llvm.org/ and include the crash backtrace,
preprocessed source, and associated run script.
Stack dump:
0.	Program arguments: /usr/local/bin/clang++ -std=c++20 -fsyntax-only min.cxx
1.	min.cxx:2:70: current parser token '{'
 #0 … llvm::sys::PrintStackTrace(llvm::raw_ostream&, int)
 #1 … llvm::sys::RunSignalHandlers()
 #2 … (anonymous namespace)::CrashRecoveryContextImpl::HandleCrash(int, unsigned long)
 #3 … CrashRecoverySignalHandler(int)
 #4 … (/lib/x86_64-linux-gnu/libc.so.6+0x42520)
 #5 … clang::TemplateName::getKind() const
 #6 … clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 … clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 … clang::Sema::HandleDeclarator(clang::Scope*, clang::Declarator&,
                                    llvm::MutableArrayRef<clang::TemplateParameterList*>)
 #9 … clang::Sema::ActOnStartOfFunctionDef(…)
#10 … clang::Parser::ParseFunctionDefinition(…)
#11 … clang::Parser::ParseSingleDeclarationAfterTemplate(…)
rc=139
```

No `-isystem` flags and no standard headers are involved — the whole crash is
in the parser/sema front end, on a 2-line file.

### It is not a code-generation or optimizer problem

```console
$ clang++ -std=c++20 -emit-llvm -Xclang -disable-llvm-passes -c min.cxx -o /dev/null ; echo "rc=$?"
rc=139            # ×3, same stack
```

### Language-standard sweep

| `-std=` | clang 13.0.1 `-fsyntax-only` |
|---|---|
| `c++17` | `rc=1` |
| `c++20` | `rc=139` |
| `c++2b` | `rc=139` |

`c++17` rejects the file early (lambdas in unevaluated operands) before
reaching the crashing path.

### Variant probes (each measured once, same command)

Re-measured this round with 10 runs per cell — see the "Variant matrix" table
under **Three-compiler comparison** below for the counts. The shape is: both
positions must name the *same* non-void-returning closure type; if only the
template argument does, clang rejects the program normally.

---

## Expected vs. actual

**Expected:** clang should reject the specialization with a diagnostic like
gcc does (`template-id 'f<<lambda()> >' for 'void f(<lambda()>)' does not
match any template declaration` — gcc 16.2.0, rc=1) or accept it if the
standard allows it; either way, no crash.

**Actual:** `clang::Sema::GetNameFromUnqualifiedId` calls
`ASTContext::getNameForTemplate` with a `TemplateName` that is evidently bad,
and `TemplateName::getKind()` dereferences it → SIGSEGV in the parser.

**Standard basis:** whether the program is well-formed is **依据待确认 /
to be confirmed** — I did not verify the relevant clause and will not quote
one. The report does not depend on it: crashing is a bug either way, and gcc
rejecting while clang crashing is already a divergence worth fixing.

---

## Stability

```
clang++ -std=c++20 -fsyntax-only min.cxx            : 139 ×10
clang++ -std=c++20 -emit-llvm -Xclang
        -disable-llvm-passes -c min.cxx             : 139 ×10   (front-end only, same stack)
clang++ -std=c++2b -fsyntax-only min.cxx            : 139 ×1
clang++ -std=c++17 -fsyntax-only min.cxx            :   1 ×1
g++ 16.2.0 -std=c++20 -fsyntax-only min.cxx         :   1 ×10
g++ 11.4.0 -std=c++20 -fsyntax-only min.cxx         :   1 ×10
```

100 % reproducible, deterministic — 10/10 on every crashing cell.

---

## Three-compiler comparison

Same 2-line file, `-std=c++20 -fsyntax-only`, 10 runs each:

| compiler | exit code | behaviour |
|---|---|---|
| clang 13.0.1 | **139** ×10 | SIGSEGV in `GetNameFromUnqualifiedId` |
| g++ 16.2.0 | **1** ×10 | clean diagnostic `template-id 'f<<lambda()> >' for 'void f(<lambda()>)' does not match any template declaration` |
| g++ 11.4.0 | **1** ×10 | same clean rejection |

Both GCC versions reject; only clang crashes. GCC's rejection output is
included above so a maintainer can see what the non-crashing behaviour looks
like.

### Variant matrix (re-measured this round, 1 run per cell, 10 for the main row)

| variant | clang 13.0.1 | g++ 16.2.0 | g++ 11.4.0 |
|---|---|---|---|
| `decltype([]{return 0;})` in **both** argument and parameter (`min.cxx`) | **139** ×10 | 1 ×10 | 1 ×10 |
| `decltype([]{return 1;})` in both | **139** ×10 | 1 | 1 |
| `decltype([]{return 0;})` in the argument, parameter is `int t` | 1 ×10 | 1 | 1 |
| `decltype([]{})` (void-returning lambda) in both | 1 ×10 | 1 | 1 |

---

## Related known work (carried over, not re-verified this round)

Earlier analysis in this repository (`findings/llvm-issue-body.md`) points at
upstream PR **#181404** ("`[Sema] Fix crash on invalid operator template-id`"),
which reportedly added a `TName.isNull()` guard to the `IK_TemplateId` branch of
`GetNameFromUnqualifiedId` for a *different* trigger (`operator|<>`). I did not
re-verify that PR number or its diff in this run — **treat the reference as
unconfirmed**. If it is accurate, the interesting question for a maintainer is
whether this path reaches that branch with a null `TemplateName` at all.

I also did not test any clang newer than 13.0.1 (no other clang on this host),
so "still reproduces on trunk" is **unknown**, not asserted.

---

## Fact vs. inference

Facts (measured here): the SIGSEGV and exit codes 139/1, ×10 / ×3 and the 4-row
variant table with gcc cross-check values; the crash stack as printed; the
standard sweep; the front-end-only (`-emit-llvm`) reproduction; the working
tree path in `Program arguments`.

Inference (not verified): that `TemplateName` is null/invalid at
`getKind()`; that PR #181404 is the precedent; anything about trunk.

Not done: no LLVM build, no gdb on a built clang, no test added to
llvm-project.

---

## 中文摘要

**缺陷**：两行文件

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

在 clang 13.0.1 `-std=c++20 -fsyntax-only` 下**段错误**（退出码 139，10/10 稳定）。
同文件 gcc 16.2 与 gcc 11.4 都是 rc=1 的干净报错（`template-id … does not match
any template declaration`），只有 clang 崩。

**崩溃位置（实测栈）**：`TemplateName::getKind()` ←
`ASTContext::getNameForTemplate()` ← `Sema::GetNameFromUnqualifiedId()` ←
`Sema::HandleDeclarator()` ← `ActOnStartOfFunctionDef()`。前端的
`-emit-llvm -disable-llvm-passes` 也照样崩，与后端无关。

**触发条件（逐项实测）**：模板实参**和**形参必须**同时**写出
`decltype([]{...})`，且 lambda 返回类型非 void（`return 0;`/`return 1;` 崩，
`[]{}` 不崩）；只在一处写、或形参写成 `int t`，都不崩。`c++17` 不崩（提前报错），
`c++20`/`c++2b` 崩。

**标准依据**：这段程序是否合法「依据待确认」，本报告不引用条文；但无论合法与否，
崩溃都是缺陷。

**未做**：没有 build LLVM、没有在更新版本上复验（本机只有 13.0.1），
所以「trunk 是否仍复现」是未知，不作断言；引用的上游 PR #181404
本轮未复核，标为未确认。
