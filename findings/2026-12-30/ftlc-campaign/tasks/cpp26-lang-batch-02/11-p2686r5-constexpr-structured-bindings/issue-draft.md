# issue draft · ftlc constexpr structured bindings: valid `constexpr auto [x, y] = arr;` rejected ("cannot decompose 'const int*'") and non-constexpr initializer accepted

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

## A. valid program rejected (`edge_constexpr_array_binding.cpp`)
```cpp
constexpr int arr[2] = {3, 4};
constexpr auto [x, y] = arr;
static_assert(x == 3 && y == 4);
int main() { return 0; }
```
- gcc 16.2.0 / clang 23.1.7: cc=0, run 0.
- ftlc 0.5.5: cc=1 `error: cannot decompose 'const int*'` at line 2 — it decays the array initializer to a pointer when decomposing a `constexpr auto [...]` binding. (Class-type constexpr bindings `constexpr auto [a,b] = std::pair(1,2)` and `constexpr auto& [x,y] = s` work on all 3 — case.cpp md5 ecae960626cdbcaee506798aadf6b2a5.)

## B. ill-formed accepted (`min_local_init.cpp`)
```cpp
struct S { int a; int b; };
int f() { S s{1,2}; constexpr auto [x, y] = s; return x + y; }
int main() { return f(); }
```
- gcc: cc=1 `error: the value of 's' is not usable in a constant expression`; clang: cc=1 `error: constexpr variable '[x, y]' must be initialized by a constant expression`.
- ftlc: cc=0, runs rc=3 (non-constexpr local bound by constexpr auto binding accepted).

**Standard / cppreference citation**:
- P2686R5 (C++26) — constexpr structured bindings and references to constexpr variables: in a `constexpr auto [a,b] = e;` declaration each element refers to a subobject of the unique variable e which must be constant-initialized ([dcl.constexpr]); array binding of an unknown-bound array is forbidden, a known-bound constexpr array binds element-wise ([dcl.struct.bind]/6).
- cppreference `language/constexpr.html`; ISO draft `dcl.struct.bind.html` §6.

**Dedup search** (`dedup-search.txt`, 2026-12-30): "structured binding constexpr" total=1 (#399 unrelated); "P0963" total=0. Not a duplicate.
