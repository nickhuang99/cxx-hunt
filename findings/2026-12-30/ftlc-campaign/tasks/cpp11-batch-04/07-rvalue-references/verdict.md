# 07-rvalue-references — 支持

**Feature**: Rvalue references (FTM)* — N2118 / N2844 / CWG1138 — ISO C++11 [dcl.ref], [class.copy]
**Why introduced**: let a reference bind to a temporary/xvalue (`T&&`), enabling move constructors and move assignment to steal resources instead of deep-copying, and reference collapsing + perfect forwarding (`std::forward`).
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/reference.html#Rvalue_references`, `.../en/cpp/language/move_constructor.html`. FTM: `__cpp_rvalue_references=200610L` on all three (ftlc also emits the older alias `__cpp_rvalue_reference`).

## 穿透性用例
- `case.cpp`: a move-aware `Buf` with copy ctor, `noexcept` move ctor and move assignment; `std::move` into a new object; move assignment from a moved-from object; rvalue-ref-qualified member functions (`int& at(int) &` vs `int at(int) &&` → `Buf(4).at(2)` prints 20); forwarding-reference `template<class T> sink(T&&)`; `std::forward<T>` in a forwarding function; `std::vector<Buf>` push_back moving (no copy); binding an rvalue ref to `std::move(lvalue)`; output includes the exact move/copy trace.
- `neg_lvalue_bind.cpp`: `int&& r = x;` — all three reject (`cannot bind rvalue reference ... to an lvalue`).
- `neg_rval_to_lref.cpp`: `int& r = 5;` — all three reject (`cannot bind non-const lvalue reference ... to an rvalue`).

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `9cb378f1c8aab663b46f30022a5b3bae` |
| neg_lvalue_bind.cpp | 1 | 1 | 1 | all reject |
| neg_rval_to_lref.cpp | 1 | 1 | 1 | all reject |

Stdout (all three, case.cpp, ~-joined): `move 3~c 3 0 2~rval-at 20~sink 3~sink 1~move 2~move 3~move 2~rr 0`.

**Verdict: 支持** — move/copy trace, ref-qualified overloads, forwarding and vector relocation match byte-for-byte; both ill-formed bindings rejected by all three.
