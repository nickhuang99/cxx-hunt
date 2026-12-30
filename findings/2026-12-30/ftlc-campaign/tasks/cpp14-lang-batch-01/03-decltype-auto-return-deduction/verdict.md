# 03-decltype-auto-return-deduction — 支持

**Feature**: decltype(auto), return type deduction for normal functions (FTM) — N3638 — ISO C++14 [dcl.spec.auto] / [dcl.type.decltype]
**Why introduced**: let ordinary functions deduce return types from their return statements (previously only lambdas), and allow `decltype(auto)` to preserve reference-ness of the return expression.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/decltype.html`, `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/auto.html`; FTM `__cpp_decltype_auto=201304L` (all three).

## 穿透性用例 (case.cpp)
`decltype(auto)` for `*p` (→int&), `(v)` (→int&), `v` (→int), `v+1` (→int), `(s.x)` (→int&), `s.x` (→int); deduced `auto` for `a+b`, `a*1.5`, ternary over structs, template `mul<T>`, lambda return, trailing return, `&v` (→int*). `static_assert` on all deduced types.
Negatives: `neg_mismatch.cpp` (inconsistent `return 1` / `return 2.5`), probe `probe_return_void.cpp` (`auto f() { return; }` deduces void).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `0059c5bfee413ded718d61ebb457b7e0` |
| neg_mismatch.cpp | 1 | 1 | 1 | all reject |
| probe_return_void.cpp | 0/0 | 0/0 | 0/0 | agree |

Stdout (all three): `i=10 add=5 to_double=3.0 choose=1 lambda=42 trail=2 s.x=77 mv=77`.

**Verdict: 支持** — positive + type assertions + negatives agree.
