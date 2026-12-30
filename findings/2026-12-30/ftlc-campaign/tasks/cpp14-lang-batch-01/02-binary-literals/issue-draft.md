# issue draft · binary literal with no digits (`0b`) accepted as a warning (ill-formed per [lex.icon])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (same in c++14/17/20/23)

**Minimal reproducer** (`min_empty_binary_literal.cpp`):
```cpp
int main() { return 0b; }
```
`FTLC_NOCACHE=1 ftlc -std=c++14 -O0 min_empty_binary_literal.cpp -o /tmp/x` → cc=0, only
`warning: numeric literal '0b' has no digits after its prefix [-Winvalid-number-literal]`; `/tmp/x` exits 0.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: both reject, cc=1.
- gcc: `error: unable to find numeric literal operator 'operator""b'`
- clang: `error: invalid digit 'b' in octal constant`

**Got (ftlc 0.5.5)**: compile rc=0, warning only (lexer_raw.cpp:1839 `warning(Warn::InvalidNumberLiteral, ..., "numeric literal '{}' has no digits after its prefix", sp)`).

**Standard / cppreference citation**:
- ISO C++14 [lex.icon]: a binary-literal is `0b`/`0B` followed by one or more binary-digit; a program containing a token that fails this rule is ill-formed and requires a diagnostic.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/integer_literal.html` (binary integer literal: `binary-prefix binary-digits`).

**Positive check**: valid binary literals (0b1010, 0B10000000, 0b...ULL suffixes, array bound, switch) agree across all three (md5 0e22288a4615fcd0b00a4bec665d55a3). `__cpp_binary_literals=201304L` in all three.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- `0b literal` → 0; `numeric literal no digits` → 1 (#1212, hex float without binary exponent — different construct); `no digits after its prefix` → #345/#541 unrelated; `author:nickhuang99 literal` → none about `0b`.
- Closest open issue: **#1212** (`ftlc accepts hexadecimal floating literals without a binary exponent`). Same family (ill-formed numeric literal accepted), different token; not a duplicate.
