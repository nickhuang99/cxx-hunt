# clang 诊断位置错位：「坏了哪一处」的精确说明（2026-12-29 06:1x，实测）

## 最小复现（4 行，含 iostream）
```cpp
#include <iostream>
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```
clang-23.1.7（Release+assertions 构建）`-std=c++20 -fsyntax-only` 报错位置落在
`/usr/lib/gcc/x86_64-linux-gnu/12/../../../../include/c++/12/iostream:17..21:N`（随机行列），
而非 v4_probe.cpp 第 3 行。

## 上游源码坏在哪一处（grep 实测）
- `clang/lib/Parse/Parser.cpp:587` `void Parser::DestroyTemplateIds()` —— 真正 `delete` TemplateIdAnnotation 的地方；
- 它经 `Parser.cpp:488 DestroyTemplateIds()` / `ParseStmt.cpp:81 MaybeDestroyTemplateIds()` 被调用（`ParseStmt.cpp:81` 在 `ParseStatementOrDeclarationAfterAttributes` 返回后）；
- `ParseDecl.cpp:7758` 的注释已说 `MaybeDestroyTemplateIds at the end of the inner statements; avoid ...` —— 说明社区知道「内层语句结束时会销毁」这件事，但**只在 ParseTypeParameter 的 default arg 与 ParseDecl.cpp:7762 做了 DelayTemplateIdDestructionRAII 的延迟**，`ParseNonTypeTemplateParameter`/`ParseFunctionDefinition` 这条「模板实参含 lambda」的路径没延迟。
- 恶化成一行的调用链（valgrind 实测）：`ParseLambdaExpressionAfterIntroducer → ParseCompoundStatementBody → ParseStatementOrDeclaration → Parser::DestroyTemplateIds (delete) → 之后 Sema::GetNameFromUnqualifiedId / Sema::HandleDeclarator / ActOnFunctionDeclarator 读已释放对象`。SourceLocation 因此被破坏，回读行表得到随机位置（在 include 链里的 iostream 随机行）。
- 与我们已有判定一致：#230513 只修了 NTTP 一路（不在 23.1.7 里，见 §4），本触发面属 #221102/#77698 同族。
