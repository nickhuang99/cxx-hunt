# 11-p2686r5-constexpr-structured-bindings — DIFF (valid program rejected; ill-formed accepted)

**Feature**: constexpr structured bindings and references to constexpr variables — P2686R5 — ISO C++26 [dcl.constexpr]
**Why introduced**: a structured binding whose initializer is a constant expression (or the binding is a reference to a constexpr variable) becomes usable in constant expressions: `constexpr auto& [x, y] = s;`, `constexpr auto [a, b] = p;`, `constexpr auto [x, y] = arr;`.
**Local sources**: cppreference `language/constexpr.html` ("Reference variables can be declared constexpr ..."), `language/structured_binding.html`; ISO draft `dcl.constexpr.html`. No FTM.

## 穿透性用例 (case.cpp + edge + min)
- `constexpr S s{3,4}; constexpr auto& [x, y] = s;` + `constexpr auto [pa, pb] = std::pair(1,2);` + `constexpr const int& r = c;` + static_assert.
- Result: all three cc=0 run `3 4 1 2 5`, md5 `ecae960626cdbcaee506798aadf6b2a5` → positive core **支持**.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 `ecae960626cdbcaee506798aadf6b2a5` |
| edge_constexpr_array_binding.cpp (`constexpr int arr[2]; constexpr auto [x,y] = arr;`) | 0 | 0 | **1** | gcc/clang cc=0; **ftlc cc=1** `error: cannot decompose 'const int*'` → DIFF (valid rejected) |
| min_local_init.cpp (non-constexpr local `S s{1,2}; constexpr auto [x,y] = s;`) | 1 | 1 | **0** | gcc/clang reject (`s is not usable in a constant expression` / must be initialized by a constant expression); **ftlc cc=0** runs rc=3 → DIFF (ill-formed accepted) |

## DIFF 1 (valid rejected): `edge_constexpr_array_binding.cpp`
`constexpr int arr[2] = {3, 4}; constexpr auto [x, y] = arr; static_assert(x == 3 && y == 4);` — gcc & clang accept; ftlc cc=1 `cannot decompose 'const int*'` (ftlc decays the array binding's variable to a pointer — it does not treat `constexpr auto [x,y] = arr` as binding elements of the constexpr array). Same failure probe: `constexpr auto [x,y] = std::pair` works but the raw array form fails; see `edge_constexpr_array_binding.cpp` and `edge_constexpr_array_binding` in result.txt. Also probe `constexpr auto [x, y] = arr;` inside main (l11a) fails similarly — ftlc error line `edge_constexpr_array_binding.cpp:2:16`.

## DIFF 2 (ill-formed accepted): `min_local_init.cpp`
`struct S{int a,b;}; int f(){ S s{1,2}; constexpr auto [x,y] = s; return x+y; }` — gcc: `s is not usable in a constant expression`, clang: `constexpr variable '[x,y]' must be initialized by a constant expression`, ftlc cc=0 (runs rc=3).

dedup: `dedup-search.txt` ("structured binding constexpr" total=1 #399 unrelated).
**Verdict: DIFF** → `issue-draft.md`.
