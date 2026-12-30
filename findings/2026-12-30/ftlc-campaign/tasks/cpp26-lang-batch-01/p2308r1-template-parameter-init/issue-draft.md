# issue draft · P2308R1: braced non-type template argument `A<{3}>` rejected

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2308R1 (DR, C++11/C++20) allows a braced-init-list as a non-type template argument
(`template-parameter-initialization`). GCC 16.2.0 and Clang 23.1.7 accept `A<{3}>` (clang warns
`-Wbraced-scalar-init`); ftlc 0.5.5 rejects it.

```cpp
template<int N> struct A {};
A<{3}> a;
int main() { return 0; }
```

**Expected**:
- gcc 16.2.0: compiles (rc=0)
- clang 23.1.7: compiles with `warning: braces around scalar initializer [-Wbraced-scalar-init]`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): `error: expected an expression but found '{'` (cc=1).

**Note**: class-type NTTP `S<P{1, 2}>` works in all three (stdout 2) — only the scalar braced form
and `A<{1+2}>` are rejected by ftlc.

**Dedup** (2026-12-30): `braced+init+template+argument` 0; `list+initialization+template+argument` 7 (unrelated);
`brace+template+argument` 5 (unrelated). No duplicate.

**Repro files**: `min.cpp`, `neg_braced_scalar.cpp` (same dir).
