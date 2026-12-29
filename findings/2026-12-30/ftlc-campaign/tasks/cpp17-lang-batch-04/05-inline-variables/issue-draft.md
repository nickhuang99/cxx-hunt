# issue draft · block-scope `inline` variable accepted (should be ill-formed in C++17)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++17 -O0` (also reproduced without -Wall and in every -std; see below)

**Minimal reproducer** (`min_block_inline.cpp`):
```cpp
int main() { inline int bad = 0; return bad; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++17 -O0 min_block_inline.cpp -o /tmp/x; echo $?` → prints `0`; `/tmp/x` exits `0`.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++17 -O0)**:
- gcc: `error: 'inline' specifier invalid for variable 'bad' declared at block scope` (cc=1)
- clang: `error: inline declaration of 'bad' not allowed in block scope` (cc=1)

**Got (ftlc 0.5.5)**: compile rc=0, no diagnostic (also with `-Wall`), program runs rc=0. Any of `-std=c++11/14/17/20/23` behaves the same (not gated on C++17).

**Standard / cppreference citation**:
- ISO C++17 [dcl.inline]/2: "The inline specifier shall not be applied to a block-scope variable."
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/inline.html` line 219: "The inline specifier cannot be used with a function or variable (since C++17) declaration at block scope (inside another function)."

**Note**: the positive inline-variable semantics (two-TU single object, `inline static` data member, implicitly-inline `constexpr static` member) work correctly — identical output and addresses across tu2.cpp (md5 21f0a571aaf5f0561fac71554e92476a).

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt for raw queries/date):
- `inline block scope` → 5 hits (#72, #541, #192, #220, #223) — all unrelated (C++23 template/lookup, Apple silicon, aggregate init, extern-in-function, a64 bootstrap).
- `inline variable` → 25 hits: none about block-scope inline variables (#922 extern-in-inline-fn, #405 global merge, #374 variable templates, #682/#647/#972 …).
- `block scope` → 21 hits: none about `inline` at block scope (#195/#681/#401/#444/#220 …).
- `inline specifier invalid` / `block-scope inline variable` → 0 relevant hits.
- Closest open issue: **#421 "Lazy parsing of templates inherently accepts invalid code"** — a different class of defect (template bodies), not block-scope inline specifiers; not a duplicate.
