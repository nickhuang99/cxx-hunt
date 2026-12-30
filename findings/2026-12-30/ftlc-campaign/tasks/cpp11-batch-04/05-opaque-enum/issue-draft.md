# issue draft · C++11: unscoped opaque enum declaration without an enum-base accepted without error

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Minimal reproducer** (`min_opaque_unscoped_no_base.cpp`):
```cpp
enum E;
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++11 -O0 min_opaque_unscoped_no_base.cpp -o /tmp/x` → rc=0, no diagnostic; `/tmp/x` exits 0.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++11 -O0)**:
- gcc: `error: use of enum 'E' without previous declaration` (cc=1)
- clang: `error: ISO C++ forbids forward references to 'enum' types` (cc=1)
An opaque-enum-declaration that is not scoped (`enum class`/`enum struct`) must carry an enum-base (`: type`) in C++11 [dcl.enum]/3; only a scoped enum may be declared opaquely without one (its underlying type defaults to `int`).

**Got (ftlc 0.5.5)**: compile rc=0 in `-std=c++11`, and also in c++14/17/20/23; `sizeof(E)` evaluates to 4 in a probe, and `enum E; enum E { A = 1 };` also compiles cleanly — the parser silently makes an `int`-backed enum.

**Standard / cppreference citation**:
- ISO C++11 [dcl.enum]/3: "opaque-enum-declaration: enum-key attribute-specifier-seq_opt identifier enum-base_opt ;" with the constraint that an enum-base may be omitted only for a scoped enumeration; for an unscoped one "the type-specifier-seq shall be present".
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/enum.html` (syntax form (3)/(4) and the "Opaque enum declaration (C++11)" paragraph; unscoped syntax is `enum name : type ;`).

**Source observation**: `src/front/parse_decls.cpp` `Parser::enum_spec()` — `bool fixed = false;` set only when `:` is consumed; the C++ branch (`if (name && cxx())`) never rejects an unscoped opaque declaration ending in `;` without a fixed underlying type, so `enum E;` reaches `new_enum()` with `underlying = int`.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; raw queries in dedup-search.txt):
- `opaque enum` → 0 hits; `enum forward declaration` / `forward enum declaration` → 2 hits (#103, #77, unrelated); `enum without underlying type` → 3 hits (#199, #646, #873, all unrelated). One follow-up query hit the anonymous rate limit (recorded honestly).
- Closest open issue: #199 — different construct, not a duplicate.
