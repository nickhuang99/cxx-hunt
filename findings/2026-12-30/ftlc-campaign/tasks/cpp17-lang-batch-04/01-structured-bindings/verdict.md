# 01-structured-bindings — 支持

**Feature**: Structured Bindings (FTM)* — P0217R3 — ISO C++17 [dcl.struct.bind]
**Why introduced**: decompose arrays / structs / tuple-like objects (pair, tuple, user tuple_size/tuple_element types) into named references in one declaration; replaces std::tie/std::get boilerplate and enables `for (auto& [k, v] : m)`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/structured_binding.html` (the three binding cases: array / tuple-like / data members+base); FTM `__cpp_structured_bindings=201606L` (gcc 201606L, clang 202411L — value differs, ftlc matches gcc).

## 穿透性用例 (case.cpp)
- array copy + reference binding (mutation visible), struct data members, `std::tuple` tuple-like path, `std::pair` + range-for, reference members (`std::pair<int&,int&>` → `decltype(rx)==int&`), const array (`const auto&` → `decltype(ca)==const int`), two structured binding declarations in one statement (C++17), initializer evaluated exactly once.
- `edge_base_binding.cpp`: binding a derived object whose only base holds the members ([dcl.struct.bind]/4 — the "E has a base class B and no non-static data members" case).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `ead7582a5f08ca41fdb612cc60ba7d71` |
| edge_base_binding.cpp | 0/0 | 0/0 | 0/0 | true, md5 `5a365511d011d8d18ee6ac8ef5b64398` |
| neg_wrong_count.cpp | 1 | 1 | 1 | all reject (3 names for 2 elements) |

Stdout (all three): `array 10 20 30 / array_ref 10 99 30 / struct 3 4.5 / tuple 1 2.5 z / range_for 44 15 / ref 11 22 / const_array 5 6 / multi 7 8 9 1.5 / eval_once 3 3`.
Boundary note (recorded, not a DIFF): `struct D2 : Base { int d; }; auto [x,y]=D2{{1},2};` — all three reject (gcc/clang: "both it and its base class have non-static data members"; ftlc: "2 names provided ... 'D2' has 1 element"). `auto [] = NoData{};` is rejected by gcc ("empty structured binding declaration") and ftlc (parse error), so the empty-identifier-list form is not portable and is not part of the shipped case.

**Verdict: 支持** — positive + base-binding cases agree byte-for-byte; negative case rejected by all three.
