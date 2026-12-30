# 10-deprecated-attribute — DIFF

**Feature**: [[deprecated]] attribute — N3760 — ISO C++14 [depr] / [dcl.attr.deprecated]; FTM `__has_cpp_attribute(deprecated) >= 201309`
**Why introduced**: standardize a way to mark an entity deprecated, optionally with a string-literal rationale that compilers surface in diagnostics.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/deprecated.html` (syntax `[[deprecated]]` or `[[deprecated(string-literal)]]`).

## 穿透性用例 (case.cpp)
`[[deprecated]]` and `[[deprecated("use new_fn instead")]]` on functions, `struct [[deprecated]]`, `enum [[deprecated]]`, member and member function, typedef; all used and summed.
`edge_has_cpp_attribute.cpp`: `__has_cpp_attribute(deprecated) >= 201309` — all three 201309.
Negatives: `neg_nonstring.cpp` (`[[deprecated(1)]]`), `neg_two_args.cpp` (`[[deprecated("a","b")]]`).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `821d52f6188a97fa9b149fb5de494c8a` |
| edge_has_cpp_attribute.cpp | 0/0 | 0/0 | 0/0 | agree |
| neg_nonstring.cpp (= min_deprecated_nonstring.cpp) | 1 | 1 | 0/0 | **DIFF** |
| neg_two_args.cpp (= min_deprecated_two_args.cpp) | 1 | 1 | 0/0 | **DIFF** |

Stdout (all three, case.cpp): `r=28`.

## DIFF — [[deprecated]] argument constraints not enforced
- `min_deprecated_two_args.cpp`: `[[deprecated("a", "b")]] int f() { return 0; }` — gcc cc=1 `wrong number of arguments specified for 'deprecated' attribute`; clang cc=1 `'deprecated' attribute takes no more than 1 argument`; ftlc cc=0 (emits a deprecation warning with message `a`, ignores second arg), runs rc=0.
- `min_deprecated_nonstring.cpp`: `[[deprecated(1)]] int f() { return 0; }` — gcc cc=1 `deprecated message is not a string`; clang cc=1 `expected string literal as argument of 'deprecated' attribute`; ftlc cc=0, only a deprecation warning; runs rc=0.
- ISO C++14 [dcl.attr.deprecated]/1: `[[deprecated]]` or `[[deprecated( string-literal )]]`; any other argument shape is ill-formed ([dcl.attr.grammar]).
- Note: both accepted in c++14/17/20/23. The positive deprecation warnings are emitted by ftlc correctly.
- Dedup (`dedup-search.txt`): "deprecated attribute", "deprecated attribute argument", "deprecated takes", "deprecated message string" → 0 hits; author:nickhuang99 deprecated → 3 hits unrelated (#1297/#1218/#1235). No duplicate.
- Draft: `issue-draft.md`.

**Verdict: DIFF** — positive attribute semantics agree, but ftlc accepts malformed `[[deprecated(...)]]` arguments that gcc=clang reject.
