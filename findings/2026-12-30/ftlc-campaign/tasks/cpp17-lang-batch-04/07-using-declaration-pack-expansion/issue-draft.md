# issue draft · using-declaration pack expansion with a missing member is accepted

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++17 -O0`

**Minimal reproducer** (`min_missing_member.cpp`):
```cpp
struct A { int f() { return 0; } };
struct B {};
template <class... Ts> struct Both : Ts... { using Ts::f...; };
int main() { Both<A, B> b; return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++17 -O0 min_missing_member.cpp -o /tmp/x; echo $?` → `0`, no diagnostic, `/tmp/x` exits 0. (Variant calling `b.f()`: ftlc compiles rc=0 and runs rc=1 — it never rejects the missing `B::f`.)

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++17 -O0)**:
- gcc: `error: 'f' has not been declared in 'struct B'` (cc=1)
- clang: `error: no member named 'f' in 'B'` (cc=1)

**Got (ftlc 0.5.5)**: compile rc=0, no diagnostic even with `-Wall` (only an unused-function warning for A::f in one variant).

**Standard / cppreference citation**:
- ISO C++17 [namespace.udecl] (a using-declarator's unqualified-id must be declared in a base class) + [temp.variadic]/5 (pack expansion semantics: the pattern is expanded element by element; an expansion whose element is ill-formed makes the program ill-formed).
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/using_declaration.html` ("Pack expansions in using-declarations", since C++17; a using-declarator names a member of a base class).

**Note**: the positive feature (Overloader `using Ts::operator()...`, `using Bases::value...` overload set, comma-separated using-declarator-list) works identically to gcc/clang, md5 7d5605a498ce453fa2c8e2935736fdaa.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30):
- `using-declaration pack expansion` → 0 hits; `pack expansion using-declaration` → 0 hits; `pack expansion in using-declaration` → 0 hits; `variadic using` → 0 hits.
- `pack expansion using` → 4 hits (#1197, #22, #359, #701) — unrelated (C++20 program fixes, Beast buffers, C++26 pack indexing, version macros).
- `using-declaration` → 56 hits; closest: **#460** (closed, derived using-declaration with private overloads), **#195** (closed, block-scope using-declaration for enumerator), **#1184** (crash after using + template) — none on pack expansion or missing members.
- `using Ts::` → 7 hits, none related.
- Closest open issue: **#421 "Lazy parsing of templates inherently accepts invalid code"** — template bodies, not using-declaration pack expansion; not a duplicate.
