# issue draft · constexpr static_cast from void* to a non-similar pointer type accepted

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2738R1 (C++26) allows `static_cast<T*>(void_ptr)` in a constant expression only when the
pointed-to type is similar to T. ftlc 0.5.5 accepts a non-similar cast; GCC/Clang reject it.

```cpp
constexpr int x = 1;
constexpr const void* p = &x;
constexpr const char* q = static_cast<const char*>(p);  // gcc/clang: error; ftlc: cc=0
int main() { return 0; }
```

**Expected**:
- gcc 16.2.0: `error: cast from 'const void*' is not allowed in a constant expression because pointed-to type 'const int' is not similar to 'const char'`
- clang 23.1.7: `error: constexpr variable 'q' must be initialized by a constant expression`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, run rc=0.

**Positive control**: the valid direction (`void* -> const int*` to the same constexpr object) works in all three (stdout 5).

**Dedup** (2026-12-30): `constexpr+static_cast` 9 hits (all unrelated); `constexpr+static_cast+void` 5 hits (unrelated);
`void*+constexpr` hit the anonymous API rate limit (403) — no duplicate found so far.

**Repro files**: `min.cpp`, `neg_dissimilar.cpp` (same dir).
