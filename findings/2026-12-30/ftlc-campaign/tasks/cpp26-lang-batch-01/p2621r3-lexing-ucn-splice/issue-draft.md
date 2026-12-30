# issue draft · Incomplete universal-character-name in string literal accepted (ftlc is lax)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: A string literal containing an incomplete universal-character-name is ill-formed
([lex.string] / [lex.phases] phase 4-5, needs 4 hex digits for `\u` and 8 for `\U`). GCC 16.2.0 and
Clang 23.1.7 reject both forms; ftlc 0.5.5 accepts them with rc=0.

```cpp
const char* s = "\u004";        // gcc/clang: error; ftlc: cc=0
const char* t = "\u00\u0041";  // gcc/clang: error; ftlc: cc=0
int main() { return 0; }
```

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++26 -O0`):
- gcc: `error: incomplete universal character name \u004`
- clang: `error: incomplete universal character name`

**Got** (ftlc 0.5.5, `-std=c++26 -O0`): compile rc=0, no diagnostic.

**Note on P2621R3**: the positive half (a UCN assembled across a line splice, `"\u00\<newline>41"`)
works in all three (stdout 65) — only the error path is missing.

**Dedup** (GitHub API `repo:rysana-os/ftlc`, 2026-12-30): `incomplete+UCN` 0; `universal+character+name+lexer` 0;
`universal+character+name` 1 (#701 FTM); unrelated #771/#824. No duplicate.

**Repro files**: `min.cpp`, `neg_incomplete_ucn.cpp` (same dir).
