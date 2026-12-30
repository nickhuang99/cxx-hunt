# 01-contextual-conversions — 支持

**Feature**: Tweaked wording for contextual conversions — N3323 — ISO C++14 [conv] / [over.match.oper] / [dcl.init]
**Why introduced**: settle the *contextual conversion to bool* wording so that an `explicit operator bool()` is honored in every boolean context (if/while/do/for condition, `!`, `&&`, `||`, `?:`), while still NOT being usable for copy-initialization.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/implicit_conversion.html` (contextual conversion to bool); ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/` ([conv]/[over.match.oper]).

## 穿透性用例 (case.cpp)
`explicit operator bool` on a class used in if / ! / && / || / ?: / while / for / do; `static_cast<bool>`, direct-init `bool direct(Flag{true})`.
Negatives: `neg_implicit.cpp` (copy-init `bool b = f;` must be ill-formed), `neg_operator_int.cpp` (`explicit operator int` is not enough for `if (x)`).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `b0d44a4566730e0fc24ba84b85a3e0ba` |
| neg_implicit.cpp | 1 | 1 | 1 | all reject |
| neg_operator_int.cpp | 1 | 1 | 1 | all reject |

Stdout (all three): `hits=9 r=10`.
Note: no feature-test macro exists for N3323 (`__cpp_*` n/a).

**Verdict: 支持** — positive case and both ill-formed negatives agree across the three compilers byte-for-byte.
