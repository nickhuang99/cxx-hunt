# 04-carries-dependency — 支持

**Feature**: [[carries_dependency]] — N2556 / N2643 — ISO C++11 [dcl.attr.depend]
**Why introduced**: let a value obtained from a `memory_order_consume` load carry its dependency chain across function calls so the compiler can avoid emitting memory fences; it is an attribute on a function declaration or on a parameter.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/carries_dependency.html`, `.../en/cpp/language/attributes.html` (no FTM of its own; `__cpp_attributes=200809L` on all three).

## 穿透性用例
- `case.cpp`: `[[carries_dependency]] int* load_ptr(std::atomic<int*>&)` on a free function declaration (attribute in the decl-specifier position is the grammar-valid place for a function); `int* use_ptr(int* p [[carries_dependency]])` attribute on a parameter; `[[carries_dependency]] int* get() const` on a member function; `memory_order_consume` load + `std::kill_dependency`; value read prints `val 7 7 7 7`.
- `neg_on_variable.cpp`: `[[carries_dependency]] int g = 1;` — per [dcl.attr.depend]/1 only on a function or parameter, so ill-formed; gcc accepts with warning (cc=0), clang rejects (cc=1), ftlc accepts (cc=0) ⇒ gcc≠clang, **not DIFF** (recorded as boundary note: ftlc agrees with gcc).
- `edge_placement.cpp`: `int* [[carries_dependency]] f(int* p)` (attribute after `int*` is a type position) — same gcc=0 / clang=1 / ftlc=0 ⇒ not DIFF.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `3ae00fdf84622e1b91c0b6ac26e3aa5d` |
| neg_on_variable.cpp | 0/1 | 1/NA | 0/1 | gcc=ftlc accept, clang reject — not DIFF |
| edge_placement.cpp | 0/1 | 1/NA | 0/1 | same as above |

Stdout (all three, case.cpp): `val 7 7 7 7`.

**Verdict: 支持** — functional behaviour (`memory_order_consume` load, dependency carry across a function/parameter/member, `kill_dependency`) matches byte-for-byte; the only disagreements have gcc and ftlc on the same side, so per the DIFF definition they are not candidate bugs.
