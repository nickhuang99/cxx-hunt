# issue draft · Encoding-prefixed string literal accepted in static_assert / attribute (unevaluated string)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: An unevaluated string ([lex.string.uneval]/1, P2361R6, C++26) shall have no encoding-prefix.
GCC 16.2.0 and Clang 23.1.7 reject `static_assert(true, L"w")`; ftlc 0.5.5 accepts it with rc=0.

```cpp
static_assert(true, L"wide");
[[deprecated(L"x")]] void f() {}
int main() { return 0; }
```

**Expected**:
- gcc 16.2.0: `error: a wide string is invalid in this context`
- clang 23.1.7: `error: an unevaluated string literal cannot have an encoding prefix`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, no diagnostic.

**Note**: numeric escape in an unevaluated string (`static_assert(true, "\x41")`) is rejected by clang only
(gcc warns by default, errors with -pedantic-errors; ftlc silent) — recorded, not part of this report.

**Dedup** (2026-12-30): `unevaluated+string+literal` 1 hit (#701 FTM, unrelated). No duplicate.

**Repro files**: `min.cpp`, `neg_prefix.cpp`, `neg_numeric_escape.cpp` (same dir).
