# issue draft · Returning a reference bound to a temporary is only warned (P2748R5)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2748R5 (C++26, [stmt.return]) makes a return statement that binds the returned reference
to a temporary expression ill-formed. GCC 16.2.0 and Clang 23.1.7 reject it as an error; ftlc 0.5.5
accepts it (at most a warning).

```cpp
const int& f() { return 42; }          // gcc/clang: error; ftlc: cc=0
struct S { int x; };
const int& g() { return S{1}.x; }      // gcc/clang: error; ftlc: cc=0
int&& h() { return 1 + 1; }            // gcc/clang: error; ftlc: cc=0
int main() { return 0; }
```

**Expected**:
- gcc 16.2.0: `error: returning reference to temporary [-Wreturn-local-addr]`
- clang 23.1.7: `error: returning reference to local temporary object`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0; `warning: returning a reference to a temporary [-Wreturn-local-addr]`.

**Related**: #1254 (open) — non-const lvalue reference bound to a class-type prvalue in a variable
initialization — same family, different construct.

**Dedup** (2026-12-30): `returning+reference+to+temporary` 0; `return+reference` 206 (#1254 among them);
`returning+reference+to+temporary+ill-formed` — see dedup-search.txt.

**Repro files**: `min.cpp`, `neg_return_ref.cpp`, `neg_return_member_of_temp.cpp`, `neg_rref.cpp` (same dir).
