# 14-p0641r2-type-mismatch-defaulted-special-members — DIFF

**Feature**: Type mismatch of defaulted special member functions — P0641R2 — ISO C++20 [dcl.fct.def.default]/2, [class.copy.ctor]/7, [class.copy.assign]
**Why introduced**: a special member function that is explicitly defaulted may have a parameter type that differs from the implicit form only in specific listed ways (e.g. a copy ctor taking `C&` instead of `const C&`, or the assignment operator's parameter by `C&`), and the "mismatch" rules for when a defaulted copy/move special member is defined as deleted were clarified.
**Local sources**: /mnt/sda3/diabloforum/cxx-2026-12-02/dcl.fct.def.default.html §2 (2.4)/(2.5) — "if F2 has a non-object parameter of type lvalue reference to const C, F1 may be of type lvalue reference to C; and if F2 has a non-object parameter of type lvalue reference to C, F1 may be of type lvalue reference to const C"; also class.copy.ctor §7/§10

## 穿透性用例 (case.cpp)
- struct B with ctors B(B&) and B(const volatile B&) (ordinary ctors, not copy ctors) and assignment operators; W with W(W&&)=default and deleted copy; C(cb) selects B(const volatile B&); B b2(b) selects B(B&)

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `48bde776daa7ddf46d8200a48621fb17` |

Stdout (all three identical): `b2.x=100 b2.y=2\nb3.x=200\nw2=3\n`

Negative: neg_deleted_move.cpp: defaulted move ctor of a wrapper over a member whose move ctor is deleted is defined as deleted → rejected by all three (1/1/1).

## DIFF — negative (ill-formed) case accepted by ftlc
min_defaulted_assign_by_value.cpp: `struct X { X& operator=(X) = default; };` — explicitly defaulting an assignment operator whose parameter is `X` by value (not a reference) is ill-formed per [dcl.fct.def.default]/2 ("explicitly defaulted special member function F1 shall differ from the implicit F2 only as allowed ..."; allowed parameter changes are only the const-lvalue-reference <-> lvalue-reference pair). gcc: "defaulted declaration 'X& X::operator=(X)' does not match the expected signature", clang: "the parameter for an explicitly-defaulted copy assignment operator must be an lvalue reference type"; ftlc accepts cc=0 (program runs rc=0).

FTM: (no FTM macro for P0641R2)

**Verdict: DIFF** — positive feature use agrees byte-for-byte (md5 48bde776daa7ddf46d8200a48621fb17); the ill-formed edge case is accepted by ftlc while gcc=clang reject → candidate bug, see `issue-draft.md`, `min_*.cpp`, `dedup-search.txt`.