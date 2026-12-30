# issue draft · ftlc accepts a structured-binding pack in a non-template context (P1061R10 — the pack identifier must declare a templated entity)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer** (`neg_non_template.cpp`):
```cpp
struct S { int a, b, c; };
int main() { S s{1,2,3}; auto [a, ...rest] = s; return a + (int)sizeof...(rest); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 neg_non_template.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**:
- gcc cc=1 `error: structured binding pack declaration outside of template`
- clang cc=1 `error: pack declaration outside of template`

**Got (ftlc 0.5.5)**: cc=0, runs rc=3 (the pack is computed correctly but the "must declare a templated entity" constraint is not enforced).

**Standard / cppreference citation**:
- cppreference `language/structured_binding.html`: "One of the identifiers in the sb-identifier-list can be preceded by an ellipsis. Such an identifier introduces a structured binding pack. **The identifier must declare a templated entity. (since C++26)**"
- ISO draft `dcl.struct.bind.html` §1: "An sb-identifier that contains an ellipsis introduces a structured binding pack ([temp.variadic])." (a pack declaration requires a templated entity).

**Dedup search** (`dedup-search.txt`, 2026-12-30): "structured binding pack" total=3 — #327 (closed, old: P1061 unsupported), #359, #399 unrelated; "structured binding constexpr" total=1 (#399 unrelated). Not a duplicate.

**Positive case**: `case.cpp` (aggregates + tuple, prefix/suffix/all-pack inside templates) agrees byte-for-byte on all three: `3 5 4 6`, md5 88ab69d1a06965199dbed9a42c19bb95.
