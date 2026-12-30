# issue draft · digit separator accepted immediately after a base indicator (`0x'1F`, `0b'1010`) — warning only

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (also c++17/20/23)

**Minimal reproducer 1** (`min_separator_after_prefix.cpp`):
```cpp
int main() { return 0x'1F; }
```
ftlc: cc=0, only `warning: numeric literal '0x'1F' has no digits after its prefix [-Winvalid-number-literal]`, run rc=31 (evaluated as 0x1F = 31).

**Minimal reproducer 2** (`min_separator_after_0b.cpp`):
```cpp
int main() { return 0b'1010; }
```
ftlc: cc=0, same warning, run rc=10 (evaluated as 10).

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: both reject, cc=1.
- gcc: `error: digit separator after base indicator`
- clang: `error: invalid suffix 'x'1F' on integer constant`

**Got (ftlc 0.5.5)**: accepted with warning only; path `/tmp/rysana-os-ftlc-04df8fc/src/front/lexer_raw.cpp:1839`.

**Standard / cppreference citation**:
- ISO C++14 [lex.icon]: digit-separator (`'`) may appear only between digits of the digit-sequence; `0x`/`0b` must be directly followed by a hexadecimal-digit / binary-digit. Ill-formed, diagnostic required.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/integer_literal.html`: "Optional single quotes (') may be inserted between the digits as a separator".

**Positive check**: `case.cpp` (separators in decimal, hex, binary, octal, floating, exponent, hex float, string/char literal, LL max) agrees on all three (md5 ef57ebb838f3c9f98733906f64557fd6); `neg_double.cpp` and `neg_trailing.cpp` rejected by all three.

**Dedup search** (GitHub API repo:rysana-os/ftlc + author:nickhuang99, 2026-12-30; see dedup-search.txt):
- `digit separator prefix` → 0; `0x' digit` → #1212, #724; `numeric literal no digits` → #1212; `no digits after its prefix` → #345/#541; `author:nickhuang99 literal` → #1246, #1235, #1228, #1212, #1223, #1215 — none about digit separators.
- Closest: **#1212** (hex float without binary exponent); related lexer family, different construct, not a duplicate.
