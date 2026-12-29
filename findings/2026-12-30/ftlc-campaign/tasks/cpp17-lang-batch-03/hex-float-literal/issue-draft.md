# issue-draft: ftlc accepts hexadecimal floating-point literals without a binary exponent (ill-formed per [lex.fcon])

**Status**: DRAFT for HP review — NOT submitted.
**Version**: ftlc 0.5.5 (x64-linux), binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, source HEAD 04df8fc49ed8 (GitHub master checked 2026-12-30: 04df8fc49ed8).
**Host**: nick-HP, Linux 5.15.0-185-generic.

**Command** (`-std=c++17 -O0`, also reproduced under `-std=c++23 -O0`):

```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 min.cpp -o a.out
```

**Minimal repro** (`min/min.cpp`):

```cpp
int main(){ double d = 0x1.8; return (int)d; }
```

**Expected**: rejected — [lex.fcon] (C++17 [lex.fcon], and the same grammar in the current working draft /mnt/sda3/diabloforum/cxx-2026-12-02/lex.fcon.html) requires the `p`/`P` binary-exponent-part in every hexadecimal-floating-point-literal:
```
hexadecimal-floating-point-literal:
    hexadecimal-prefix hexadecimal-fractional-constant binary-exponent-part floating-point-suffix(opt)
    hexadecimal-prefix hexadecimal-digit-sequence     binary-exponent-part floating-point-suffix(opt)
```
gcc 16.2.0: `error: hexadecimal floating constants require an exponent` (rc=1)
clang 23.1.7: `error: hexadecimal floating literal requires an exponent` (rc=1)
cppreference `language/floating_literal.html`: "The exponent is never optional for hexadecimal floating-point literals".

**Got**: ftlc compiles rc=0 with **no diagnostic**; the program runs and `0x1.8` evaluates to 1.5 (run rc=1 for `(int)1.5`).

Same family, all accepted by ftlc rc=0:
- `0x1p`      → ftlc only warns `warning: exponent has no digits in '0x1p' [-Winvalid-number-literal]` then rc=0 (gcc/clang error)
- `0x.p0`     → ftlc rc=0 with only `unused variable` warning (gcc `no digits in hexadecimal floating constant`, clang `requires a significand`)
- `0x.p`      → ftlc rc=0 (gcc/clang error)
- `0x1.8p2q`  → ftlc rc=0 with only `unused variable` warning (gcc `unable to find numeric literal operator 'operator""q'`; clang accepts with warning)

**Why this looks like a bug, not a documented difference**: docs/differences.md has no entry about hexadecimal floating literals; [lex.fcon] makes the exponent mandatory. Likely the lexer accepts a hex float without checking the exponent part (`p` missing or with no digits).

**GitHub duplicate search** (2026-12-30, api.github.com/search/issues, repo:rysana-os/ftlc):
- `hexadecimal in:title` → 0
- `hex+literal in:title` → 0
- `0x1 in:title` → 0
- `exponent in:title` → 0
- `hexadecimal+floating+point+literal in:title` → 0
- `hexadecimal+floating+exponent` → 0
No existing issue found.
