# issue draft · Duplicate `_` function parameters accepted under P2169R4

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: P2169R4 (C++26) lets a `_` variable / non-static data member / structured binding / lambda
capture be redeclared in the same scope — but function parameters must still be uniquely named.
`void f(int _, double _) {}` is rejected by GCC 16.2.0 and Clang 23.1.7; ftlc 0.5.5 accepts it.

```cpp
void f(int _, double _) {}
int main() { f(1, 2.0); return 0; }
```

**Expected**:
- gcc: `error: conflicting declaration 'double _'`
- clang: `error: redefinition of parameter '_'`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, run rc=0.

**Positive control**: block-scope duplicate `auto _ = 42; auto _ = 0;`, `auto [_, _] = pair`, duplicate
non-static members `struct M { int _; int _; }` all work in all three; using a redeclared `_` is rejected by all three.

**Dedup** (2026-12-30): `placeholder+parameter` 5 hits (#1180/#1104/#726/#303/#701 — unrelated);
`placeholder+variable` 2 (#303/#701 — unrelated). No duplicate.

**Repro files**: `min.cpp`, `neg_dup_param.cpp`, `neg_ambiguous_use.cpp` (same dir).
