# Issue draft (candidate bug — HP 须复现后才提)

**Title**: C++: `typename` is not diagnosed as missing before a dependent qualified-name in a template body (P0634R3 is context-restricted)

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 neg_needs_typename.cpp -o out`
**Standard**: ISO C++20 [temp.res]/5 (typename disambiguator) — a dependent qualified-id used in an expression context must be prefixed with `typename`; P0634R3 only makes `typename` optional in type-only contexts (cppreference `language/dependent_name.html`: "In some contexts, only type names can validly appear ... no typename is required" — a declaration `S<T>::type x = 3;` inside a template body is NOT one of them).
**Dedup**: GitHub search:
- `repo:rysana-os/ftlc typename dependent scope` → 1 hit #1111 open "C++: instantiating a template reinterprets T::type * p as a declaration without typename" (opposite direction: ftlc mis-parses an expression with typename-less multiple); our repro is a declaration `S<T>::type x = 3;` accepted without diagnostic.
- `repo:rysana-os/ftlc missing typename` → 0; `repo:rysana-os/ftlc typename required` → rate-limited at the time (see dedup-search.txt; two queries returned 0 hits).
- Our own 41 issues (#1211-#1263): none.
**Note**: ftlc also accepts it under `-std=c++17` (so it is not a P0634R3 regression but a missing diagnostic).

## neg_needs_typename.cpp (minimum)
```cpp
template <class T> struct S { using type = int; };
template <class T> int g() { S<T>::type x = 3; return x; }
int main() { return g<int>(); }
```
**Expected** (gcc 16.2.0): `error: need 'typename' before 'S<T>::type' because 'S<T>' is a dependent scope`
**Expected** (clang 23.1.7): `error: expected ';' after expression` (missing typename parse error)
**Got** (ftlc 0.5.5): compiles rc=0, runs rc=3 (returns 3 — accepted as a declaration).
