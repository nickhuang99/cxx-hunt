# 08-template-template-dr98 — DIFF

**Feature**: DR98: Matching of template template-arguments excludes compatible templates (FTM)* — P0522R0 — ISO C++17 [temp.arg.template]
**Why introduced**: a template template-argument A is matched against parameter P by partial ordering ("P is at least as specialized as A") instead of requiring exact parameter correspondence, so a template with a defaulted extra parameter or a parameter pack matches a `<class>` parameter.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html` — "Template template arguments" section: `X<A> xa; X<B> xb; // OK after P0522R0 — Error earlier: not an exact match; X<C> xc; // OK after P0522R0`, `Y<A> Y<B> Y<C>`, `Z<D> zd; // OK after P0522R0`. FTM `__cpp_template_template_args=201611L` (all 3).
NOTE: cppreference says clang disables P0522 by default — on this clang 23.1.7 with `-std=c++17` it is ENABLED (all cases compile).

## Positive (case.cpp)
- `X<A>`, `X<B>` (template with defaulted 2nd param — the DR98 case), `X<C>` (pack matches one parameter)
- `Y<B>`, `Y<C>` (pack parameter) and `Y<A>` instantiation validity
- `takes_one<B>` (DR98 motivation: defaulted extra parameter against a `<class>` parameter)
- `Z<D>` (template <auto n> matched by a template <int> parameter — parameter more specialized than argument)
All three: cc=0 run=0, SAME OUT md5 `87069a677b8b7711b75e68399524a043`
stdout: `X<A> 10 1 / X<B> 10 2 / X<C> 10 3 / Y<B> 20 2 / Y<C> 20 3 / Y<A> 20 / takes_one<B> 200 / Z<D> 4000`

## Negative — DIFF (kind mismatch accepted)
`neg_not_specialized.cpp` / `min_kind_mismatch.cpp`:
```cpp
template <int> struct SI {};
template <template <class> class P> struct X {};
X<SI> x;
int main() { return 0; }
```
| compiler | cc | first diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `error: type/value mismatch at argument 1 in template parameter list for 'template<template<class> class P> struct X'` |
| clang 23.1.7 | 1 | `error: template argument for non-type template parameter must be an expression` |
| ftlc 0.5.5 | **0** | (no diagnostic; binary runs rc=0) |

Rule: [temp.arg.template] — a template <int> (non-type parameter) is not a type-template argument for a template <class> parameter; cppreference template_parameters.html "type/value mismatch" and the `FA<SI>()` error example. Note ftlc does report an error only when the mismatched parameter is actually used (`P<int>::id()` → "expected '(' but found '>'" with `note: in instantiation of 'X<tt:SI@0>::tag'`), so the template-template kind check itself is missing at argument-binding time.

**Verdict: DIFF** — P0522R0 relaxed matching works identically on all three in `-std=c++17`; the ill-formed kind mismatch is accepted by ftlc → candidate bug, see `issue-draft.md`.
