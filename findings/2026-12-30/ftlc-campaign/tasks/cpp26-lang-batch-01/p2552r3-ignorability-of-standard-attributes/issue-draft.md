# issue draft · Standard attribute argument forms are not validated (P2552R3)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2552R3 (DR20) makes standard attributes non-ignorable: their argument clauses must be
diagnosed. ftlc 0.5.5 silently accepts `[[nodiscard(1)]]`, `[[deprecated(1, 2)]]` and
`auto [a [[nodiscard(1)]], b] = ...;`; GCC 16.2.0 and Clang 23.1.7 reject all three.

```cpp
[[nodiscard(1)]] int f();        // gcc/clang: error; ftlc: cc=0
[[deprecated(1, 2)]] int g();    // gcc/clang: error; ftlc: cc=0
int main() { return 0; }
```

**Expected**:
- gcc: `error: expected string-literal before numeric constant`
- clang: `error: expected string literal as argument of 'nodiscard' attribute`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, no diagnostic.

**Dedup** (2026-12-30): `nodiscard+attribute` 0; `nodiscard+string+literal` 0; `attribute+argument` 20 (all unrelated). No duplicate.

**Repro files**: `min.cpp`, `neg_nodiscard_arg.cpp`, `neg_deprecated_arg.cpp` (same dir).
