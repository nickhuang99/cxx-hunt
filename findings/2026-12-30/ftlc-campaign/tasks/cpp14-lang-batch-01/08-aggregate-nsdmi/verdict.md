# 08-aggregate-nsdmi — DIFF

**Feature**: Aggregates with default member initializers (NSDMI) (FTM) — N3653 — ISO C++14 [dcl.init.aggr]
**Why introduced**: in C++11 a class with a default member initializer was not an aggregate; C++14 lifts that so `S{...}` works and omitted members take their NSDMI; FTM `__cpp_aggregate_nsdmi=201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/aggregate_initialization.html` ("no base classes (until C++17)", "no private or protected direct non-static data members", "no default member initializers (since C++11) (until C++14)").

## 穿透性用例 (case.cpp)
`S{2,3}`, `S{2}`, `S{}` (NSDMI expressions, including dependent on earlier member `c = a + 2`), nested aggregate, array member with NSDMI, `constexpr T ct{5,6}`.
Negatives: `neg_too_many.cpp` (too many init-clauses — all three reject), `neg_base_class.cpp` (class with a base class and NSDMI: not an aggregate in C++14), `neg_private.cpp` (class with private member: not an aggregate).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `d3ee1549ce92b469502e2b08a89a6119` |
| neg_too_many.cpp | 1 | 1 | 1 | all reject |
| neg_base_class.cpp (= min_aggregate_base_class.cpp) | 1 | 1 | 0/5 | **DIFF** |
| neg_private.cpp (= min_aggregate_private.cpp) | 1 | 1 | 0/2 | **DIFF** |

Stdout (all three, case.cpp): `s1=2,3,4 s2=2,0,4 s3=1,0,3 t=10,20 7,20 7,8 n=10,20,9 n2=10,20,5 wa=7,8,9 wa2=1,2,3`.

## DIFF — non-aggregate classes brace-initialized without diagnostic in C++14
- `min_aggregate_base_class.cpp`: `struct B { int b; }; struct D : B { int d = 1; }; int main() { D d{{2}, 3}; return d.b + d.d; }`
  - gcc: cc=1 `no matching function for call to 'D::D(<brace-enclosed initializer list>)'`; clang: cc=1 `no matching constructor for initialization of 'D'`; ftlc: cc=0, no diagnostic, rc=5.
- `min_aggregate_private.cpp`: `class P { int a = 1; public: int b = 2; }; int main() { P p{1, 2}; return p.b; }`
  - gcc/clang cc=1; ftlc cc=0, no diagnostic, rc=2.
- Both accepted by ftlc in every -std (c++14/17/20/23) — the base-class-onward aggregate change only arrived in C++17 and private members never allow aggregate init. ftlc's own `std::is_aggregate<D>` is 1 even at c++14.
- ISO C++14 [dcl.init.aggr]/1: aggregate has no base classes (C++14) and no private/protected non-static data members; initialization of such a class must be ill-formed.
- Dedup (`dedup-search.txt`): #1236 (C++11 NSDMI aggregate accepted without error — the *opposite* direction, accepts valid where C++11 forbids), #1289 (C++20 designated initializers on a non-aggregate), #1234 (`is_aggregate` trait wrong), #344 (overload resolution braced aggregate). None covers brace-initialization of a base-class or private-member class in C++14. Closest: #1289 / #1236, different constructs.
- Draft: `issue-draft.md`.

**Verdict: DIFF** — the NSDMI aggregate positive agrees, but ftlc accepts aggregate initialization of non-aggregates that gcc=clang reject.
