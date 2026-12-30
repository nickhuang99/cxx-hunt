# issue draft · N2541: ftlc accepts trailing return type on a function that is not declared `auto`

**Version**: ftlc 0.5.5 (x64-linux), binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (source HEAD 04df8fc49ed8)
**Host**: Linux 5.15.0-185-generic
**Standard**: C++11 [dcl.fct]/1.3 (`-std=c++11`): "If the trailing-return-type is present, T shall be the single type-specifier auto"

**Summary**: `int b() -> int { return 2; }` — a trailing return type on a function whose decl-specifier is not `auto` — is ill-formed in C++11 ([dcl.fct]/1.3). GCC 16.2 and Clang 23.1.7 reject it; ftlc accepts it silently and compiles a working binary (the `-> int` overrides the leading `int`).

**Minimal repro** (`repro_trailing_nonauto.cpp`, 2 lines):
```cpp
int b() -> float { return 2.5f; }
int main() { return (int)(b() * 2); }
```

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++11 -O0`):
- gcc: `error: 'b' function with trailing return type not declared with 'auto' type specifier` (cc=1)
- clang: `error: function with trailing return type must specify return type 'auto', not 'int'` (cc=1)

**Got** (ftlc 0.5.5, `-std=c++11 -O0`): cc=0 (no diagnostic); binary runs rc=5.

**Also accepted by ftlc, rejected by gcc=clang** (same family, all in this folder):
- `tr_nonauto_void.cpp`: `void v() -> void {}` → gcc/clang cc=1, ftlc cc=0
- `tr_decltype.cpp`: `decltype(0) d() -> int { return 3; }` → gcc/clang cc=1, ftlc cc=0
- `neg_nonauto_trailing.cpp`: `auto a()->int` (ok) + `int b()->int` (bad) → gcc/clang cc=1, ftlc cc=0

**Source hint**: `src/front/parse_decls.cpp` ~4556: `else if (accept(Tok::Arrow)) { ... ret = type_name(); ... }` parses the trailing type as the return type without checking that the preceding decl-specifier sequence is exactly `auto` (the `auto_trailing_return()` helper at ~3516 is only used to decide whether `auto` is to be *deduced*).

**Dedup search** (GitHub API, repo:rysana-os/ftlc, 2026-12-30): see `dedup-search.txt`.
- `"trailing return" auto` → 7 hits: #1221, #1191, #1175, #640, #50, #162, #69 — none about the missing "must be auto" diagnostic.
- `trailing return type without auto` → 0; `"function with trailing return type"` → 0; `non auto trailing` → 1 (#791, unrelated); `"dcl.fct" trailing` → 0.
- No duplicate found.
