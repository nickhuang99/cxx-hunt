# issue draft · P2290R3 empty delimited escape sequences accepted without error

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: ftlc accepts empty delimited escape sequences in string literals —
`\x{}`, `\o{}`, `\u{}` — which GCC 16.2.0 and Clang 23.1.7 reject.

```cpp
int main() { const char* s = "\x{}"; return s[0]; }   // gcc/clang: error; ftlc: rc=0
int main() { const char* s = "\o{}"; return s[0]; }   // gcc/clang: error; ftlc: rc=0
int main() { const char* s = "\u{}"; return s[0]; }   // gcc/clang: error; ftlc: rc=0 (run rc=117)
```

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++23 -O0`):
- gcc: `error: empty delimited escape sequence`
- clang: `error: delimited escape sequence cannot be empty`

**Got** (ftlc 0.5.5, `-std=c++23 -O0`): compile rc=0 for all three; `\x{}` and `\o{}` evaluate to a
zero byte (empty C string), `\u{}` stays the literal text `u{}` (bytes 117 123 125) and the
binary exits 117.

**Source hint** (`/tmp/rysana-os-ftlc-04df8fc/src/front/lexer_raw.cpp`, escape()):
- `case 'o':` (~line 922) `for (++p; p < end && *p >= '0' && *p <= '7'; ++p) v = v * 8 + ...;` —
  empty body / no `{...}`-present check; zero digits yields `return 0`.
- `case 'x':` (~line 932) same loop; `braced` accepted with zero hex digits.
- `case 'u'/'U'` go through `ucn()` which does reject `q == p + 2` (empty), but the literal path
  used here does not surface it as an error.

**Repro files**: `neg_empty_hex.cpp`, `neg_empty_oct.cpp`, `neg_empty_ucn.cpp` (same dir).

**Dedup search** (GitHub API, repo:rysana-os/ftlc, 2026-12-30):
- `delimited+escape` → 0 hits
- `empty+delimited` → 0 hits
- `escape+sequence+empty` → 0 hits
- `empty+escape` → 4 hits (#992, #411, #789, #701 — unrelated)
- No duplicate found.
