# 02-nsdmi — DIFF

**Feature**: Non-static data member initializers (FTM)* — N2756 — ISO C++11 [class.base.init]/9, [dcl.init.aggr]/1
**Why introduced**: allow a default member initializer on a non-static data member (`int a = 5;` / `int d{2.5};`) used by any constructor that does not override it, removing the need to repeat the same initializer in every ctor.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/data_members.html#Non-static_data_members`, `.../en/cpp/language/aggregate_initialization.html` ("no brace-or-equal-initializers for non-static data members (until C++14)"). MIRROR URL path, C++11 rule: an *aggregate* has no brace-or-equal-initializers.
FTM: ftlc defines `__cpp_nsdmi=200809L` (matches gcc/clang); ftlc additionally defines `__cpp_aggregate_nsdmi=201304L` under `-std=c++11` (gcc/clang do not) — a C++14 macro in a C++11 mode, recorded as a #701-class FTM observation (not re-filed).

## 穿透性用例
- `case.cpp`: default ctor uses NSDMI; `S(int)` overrides `a` while `b` still derives from `a`; `S(int,int)` overrides `b`; copy ctor; brace-form NSDMI `double d{2.5}`; NSDMI on array member `int xs[3]={1,2,3}` + `std::string name="arr"`; default-init vs value-init of a class with NSDMI (`NoUserCtor a0; a1{}; a2=NoUserCtor()`); template NSDMI `T v = T();`.
- `edge_dynamic_nsdmi.cpp`: NSDMI with side effect (non-constant expression) runs once in the ctor — all three print `nsdmi-runs` then `dyn 42`.
- `min_aggregate_nsdmi_cpp11.cpp`: (DIFF repro) `struct A { int x = 1; int y; }; A a = {1, 2};` — in C++11 a class with an NSDMI is **not** an aggregate.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `d66dda07df553ef5e2b7458094b64693` |
| edge_dynamic_nsdmi.cpp | 0/0 | 0/0 | 0/0 | true, md5 `f0c3f6fb7d6f787da150ce6982d2995e` |
| min_aggregate_nsdmi_cpp11.cpp | **1** | **1** | **0** (run rc=3) | **DIFF** |

Stdout (all three, case.cpp): `s0 5 6 init 2.5 s1 10 11 s2 5 20 s3 10 11 arr 1 2 3 arr a 7 9 7 9 7 9 bi 0 3 bd 0.0 3.0`.

### DIFF detail
- Repro: `min_aggregate_nsdmi_cpp11.cpp` = `struct A { int x = 1; int y; }; int main() { A a = {1, 2}; return a.x + a.y; }`
- gcc 16.2.0: `error: could not convert '{1, 2}' from '<brace-enclosed initializer list>' to 'A'` (cc=1)
- clang 23.1.7: `error: no matching constructor for initialization of 'A'` (cc=1)
- ftlc 0.5.5: cc=0, no diagnostic; generated binary runs and returns 3.
- Standard: C++11 [dcl.init.aggr]/1 — an aggregate has "no brace-or-equal-initializers for non-static data members"; C++11 [class.base.init]/9 only permits NSDMI on a member of a class that is not an aggregate? (the aggregate restriction is the operative rule in C++11; it was lifted for C++14 by N3653). Verified with `-std=c++14/17/20`: all three rc=0, so the divergence is specific to `-std=c++11` (which is this batch's mandate).
- ftlc source pointer (observation): `src/front/ast.h:121 is_aggregate()` returns true for every struct/array, and `src/front/sema_classes.cpp` has no C++11 guard for NSDMI-aggregate-ness — the front end never checks whether a class has a brace-or-equal-initializer before treating it as an aggregate.
- Dedup: see `dedup-search.txt` — `aggregate nsdmi` 0 hits, `aggregate default member initializer` 0 hits, `aggregate initializer` 11 hits (#567/#344/#1120/#365/#185/#107/#201/#332/#9/#169) all about aggregate *initialization* semantics, none about NSDMI disqualifying aggregate-ness in C++11. Closest generic: #332 (closed, aggregate init with ctor) — not a duplicate. Draft in `issue-draft.md`.

**Verdict: DIFF** — positive behaviour matches byte-for-byte, but ftlc accepts an ill-formed C++11 aggregate initialization of a class carrying an NSDMI while gcc=clang reject it.
