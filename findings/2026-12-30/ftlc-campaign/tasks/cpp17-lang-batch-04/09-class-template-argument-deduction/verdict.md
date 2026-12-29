# 09-class-template-argument-deduction — 支持

**Feature**: Class template argument deduction (FTM)* — P0091R3 — ISO C++17 [over.match.class.deduct]
**Why introduced**: deduce class template arguments from constructor arguments: `std::pair p{1,2.5}; std::vector v{1,2,3}; Box bx(42);` — implicit guides plus user-defined deduction guides.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/class_template_argument_deduction.html` (implicitly-generated deduction guides, user-defined guides, container iterator_traits example, explicit ctor/copy-init). FTM `__cpp_deduction_guides=201703L` (all 3).

## 穿透性用例 (case.cpp)
- implicit guide from a constructor (Box<int>, Box<double>);
- std::pair / std::tuple / std::vector CTAD with `static_assert` on the deduced types;
- user-defined deduction guide (`container(Iter,Iter) -> container<iterator_traits<Iter>::value_type>`, pointer pair → container<int>);
- template constructor (T from the second argument), explicit constructor in direct-init, copy deduction candidate (`Box copy_of_bx = bx;`).
Negative `neg_conflicting.cpp`: `Pair2 p{1, 2.0};` — conflicting T=int vs double.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `b3fbb4f44e773d5c4c813fedb0eefea9` |
| neg_conflicting.cpp | 1 | 1 | 1 | all reject (deduction failed / no viable guide / cannot deduce) |

Stdout (all three): `box 42 2.5 / std 1 2.5 1 2 3 / guide 12 / template_ctor 8 / explicit 5 / copy 42`.
Note (probed, excluded from the shipped case because all three reject): `template <class T> struct Agg; Agg ag{3,4};` — aggregate CTAD of a class template with no constructor is rejected by gcc & clang (C++17 has no aggregate CTAD; P1816 came in C++20) and ftlc accepts `D d{(int*)0,...}` only for constructor templates. The alias-template-in-constructor context from cppreference (B example with a 2-parameter ctor `B(U, TA<U>)`) fails on gcc as well in the literal 2-arg form (`couldn't deduce template parameter 'T'`); the 1-arg equivalent `D{(int*)0, (char*)0}` with `D(U, T)` passes on all three and is what the case ships.

**Verdict: 支持**
