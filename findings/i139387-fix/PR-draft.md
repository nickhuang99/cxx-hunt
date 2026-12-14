# PR draft — Fix crash in GetNameFromUnqualifiedId on empty TemplateName (llvm/llvm-project#139387)

> **DRAFT — NOT SUBMITTED.** Operator review required before posting. Reproduce with source-built clang-16.

## Summary (root cause, 3 sentences)

`Sema::GetNameFromUnqualifiedId()`'s `IK_TemplateId` case passed `Name.TemplateId->Template.get()` straight to `ASTContext::getNameForTemplate()` without checking for an empty `TemplateName`. For a malformed explicit specialization whose template argument is a lambda expression in `decltype`, that `TemplateName` can be empty; `getNameForTemplate()` immediately calls `getKind()` on it, which dereferences null storage and crashes. Other failure paths in the same function already guard with `if (...isNull()) return DeclarationNameInfo()`; this path was missing the same guard.

## Patch (7 lines, clang/lib/Sema/SemaDecl.cpp)

```diff
   case UnqualifiedIdKind::IK_TemplateId: {
     TemplateName TName = Name.TemplateId->Template.get();
     SourceLocation TNameLoc = Name.TemplateId->TemplateNameLoc;
+    if (TName.isNull())
+      return DeclarationNameInfo();
     return Context.getNameForTemplate(TName, TNameLoc);
   }
```

## Red/green evidence (rc + diagnostic text)

Reproducer (self-contained, no external headers):
```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```
Command: `clang++ -std=c++20 -fsyntax-only repro.cpp`

| | rc | diagnostic |
|---|---|---|
| **Unpatched** clang-16 | 1 | `PLEASE submit a bug report to ...` (SIGSEGV; stack: `TemplateName::getKind` ← `getNameForTemplate` ← `GetNameFromUnqualifiedId` ← `HandleDeclarator`) |
| **Patched** clang-16 | 1 | `error: declarator requires an identifier` — normal diagnostic, no crash ("PLEASE submit" count = 0) |

Control (no regression on valid code): `template<class T> void g(T){}; template<> void g<int>(int){}` and the member-template equivalent — both rc=0 before and after.

## Regression

`llvm-lit` on SemaCXX template-specialization subset: 3/3 PASS (`template-specialization.cpp`, `template-specialization-fatal.cpp`, `invalid-template-specifier.cpp`, exit 0).

## Known limitations (honest)

- The issue's *original* reproducer uses a constructor with a `delegate<>` type. My locally reconstructed `delegate` definition did not reproduce the original crash on either clang-16 or clang-17 (both emit ordinary type errors), so that path is **not** covered by this patch's verification; it may require the original reporter's exact `delegate` header.
- The patched diagnostic wording (`declarator requires an identifier`) differs from clang-17's (`no function template matches`) because returning an empty name routes to a different upstream diagnostic path; both avoid the crash.

## Submission checklist (blocked on operator)

- [ ] Operator approves posting under their account (human identity; no AI/automation disclosure per their instruction)
- [ ] Final verbatim review of body and patch
- [ ] Submit as PR or issue comment — **not done**
