# 02-p2893r3-variadic-friends — DIFF (three gaps, two directions)

**Feature**: Variadic friends — P2893R3 — ISO C++26 [dcl.friend] (`friend type-specifier-list` with pack expansion `friend Ts...;`)
**Why introduced**: a class-template could not befriend its whole parameter pack (`friend Ts...;`); C++26 adds `friend type-specifier-list` where each specifier is a class (or `...` pack expansion).
**Local sources**: cppreference `language/friend.html` (Syntax row 5, `friend-type-specifier-list (since C++26)`), `feature_test.html` (`__cpp_variadic_friend 202403L`); ISO draft `dcl.friend.html`.
**FTM**: `__cpp_variadic_friend` — gcc 202403L, clang 202403L, ftlc MISSING (known #701 class, not re-reported).

## 穿透性用例 (case.cpp)
- `template<class... Ts> struct H { friend Ts...; private: int h = 42; };` + `H<F1>`, `H2<G1, G1>`; friends read the private member → all three same out `42 9`, md5 `93bd106024f81a965d274d87a548900b`.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out `42 9`, md5 `93bd106024f81a965d274d87a548900b` |
| min_friend_list.cpp | 0 | 0 | **1** | gcc/clang rc=7; **ftlc rejects valid** |
| min_friend_pack_overgrant.cpp | **1** | **1** | **0** | gcc/clang reject; **ftlc accepts** (rc=7) |
| min_undeclared.cpp | **1** | **1** | **0** | gcc/clang reject; **ftlc accepts** |

## DIFF 1 (valid program rejected — ftlc cc=1, gcc=clang cc=0)
`min_friend_list.cpp`: `struct Y { friend class A, B; private: int x = 7; };` (both A and B declared). gcc/clang accept and run rc=7; ftlc 0.5.5 cc=1 `error: 'x' is a private member of 'Y'` → ftlc parses `friend class A, B;` as if only `A` were the friend (the comma list after `friend class` is not honoured: only the first specifier gets friendship) — C++26 `friend-type-specifier-list` (and the pre-C++26 form has no `friend class A, B` at all, so ftlc should either reject the syntax or grant both). `min_friend_list.cpp` 最小复现。

## DIFF 2 (ill-formed accepted by ftlc — `friend Ts...;` grants friendship to nobody/too many)
- `min_friend_pack_overgrant.cpp`: `template<class... Ts> struct Y { friend Ts...; private: int x = 7; }; struct F { int get(Y<A>& y) const { return y.x; } };` with `A` the only template arg: ftlc cc=0 (rc=7) — a non-friend `F` reads `Y<A>::x` (private). gcc/clang cc=1 `'x' is a private member of 'Y<A>'`. i.e. ftlc's `friend Ts...;` silently grants nothing/global access instead of the pack members.
- `min_undeclared.cpp`: `struct Y { friend class A, B; ... }` with `B` never declared → gcc/clang cc=1 (`'B' has not been declared`), ftlc cc=0. (C++26 [dcl.friend] 4/5: a simple-type-specifier is NOT a declaration.)
- dedup: `dedup-search.txt`; candidates #48/#1106/#1272/#380 are unrelated (they are about friend function lookup/inline).

**Verdict: DIFF** — positive `friend Ts...` use agrees byte-for-byte, but both the comma friend-list (valid rejected) and the friend-pack over-grant (ill-formed accepted) diverge → see `issue-draft.md` (two candidates), `dedup-search.txt`.
