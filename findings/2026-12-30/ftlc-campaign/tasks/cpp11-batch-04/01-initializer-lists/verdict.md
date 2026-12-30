# 01-initializer-lists — 支持

**Feature**: Initializer lists (FTM)* — N2672 — ISO C++11 [dcl.init.list], [over.match.list]
**Why introduced**: list-initialization `T x{...}`/`T x = {...}` gives a uniform brace syntax for aggregates, containers, and user types via `std::initializer_list<T>`, and forbids narrowing conversions in the braced form.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/list_initialization.html`, `.../en/cpp/utility/initializer_list.html`, `.../en/cpp/language/aggregate_initialization.html`. FTM: ftlc/gcc/clang all `__cpp_initializer_lists=200806L`.

## 穿透性用例
- `case.cpp`: aggregate `Point{3,4}`, arrays with/without `=`, `std::vector<int> v{10,20,30}` vs `vector(3,7)` ctor disambiguation, empty `vector<int> empty{}`, user `std::initializer_list` ctor `Bag{1,2,3,4,5}` (truncation at 4), `std::string{"lit"}`, paren ctor via braces `Two{2,5}`, `std::initializer_list<int>` function arg, template `initializer_list<T>`, `std::max({2,9,4})`, range-for over `{1,2,3}`.
- `edge_prefer_il.cpp`: `int z{}` value-init, `int* p{}` null, `initializer_list` ctor preferred over `(int,int)` (`[over.match.list]`), nested `vector<vector<int>>` braces.
- `neg_narrowing.cpp`: `int i{2.5}` + `char c{300}` — narrowing ([dcl.init.list]/7).
- `neg_explicit_copy_list.cpp`: `E e = {1}` with `explicit E(int)` — copy-list-init must not use explicit ctor.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `1dbc10af7974b7cb7ba061ae8fe020cf` |
| edge_prefer_il.cpp | 0/0 | 0/0 | 0/0 | true, md5 `7b861505d54053121fc2a142d386e6b7` |
| neg_narrowing.cpp | 1 | 1 | 1 | all reject (narrowing) |
| neg_explicit_copy_list.cpp | 1 | 1 | 1 | all reject (explicit ctor in copy-list-init) |

Stdout (all three, case.cpp): `p 3 4 a 1 2 3 a2 5 6 v 10 20 30 v3 7 7 7 empty 0 bag 4 1 4 s 3 t 7 10 tot 15 mn -1.50 mx 9 acc 6`.

**Verdict: 支持** — positive + boundary agree byte-for-byte, both negative cases rejected by all three with matching semantics.
