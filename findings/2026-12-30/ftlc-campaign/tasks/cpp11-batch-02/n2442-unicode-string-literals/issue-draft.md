# issue draft · DIFF-2: char16_t character literal outside the BMP accepted (u'\U0001F600')

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**DIFF-1 (NOT a new issue — known)**: `const char* p = u8"hi";` is accepted by gcc/clang in `-std=c++11` (`u8"..."` is `const char[]` before C++20), but ftlc rejects it because it types every `u8` literal as `const char8_t[...]`. This is **known #16** (closed 2026-12-26; maintainer: "By design: FTLC compiles C++ as C++23 today. `u8` literals are `char8_t`.") and open **#1215** (`u8'a'` under `-std=c++17`). Per the batch constraint, known issues are not re-opened. Repro: `repro_u8_ptr.cpp`; probe `ext_u8ptr.cpp`.

**DIFF-2 (new candidate)**: a UTF-16 character literal whose code point does not fit in one 16-bit code unit is ill-formed (`[lex.ccon]`: value equal to the ISO/IEC 10646 code point provided it is representable with a single UTF-16 code unit, 0x0-0xFFFF; cppreference `language/character_literal.html`, "Non-encodable characters"). GCC 16.2 and Clang 23.1.7 reject; ftlc accepts and truncates.

```cpp
// repro_char16_surrogate.cpp
#include <cstdio>
int main(){ const char16_t c = u'\U0001F600'; printf("%04x\n", (unsigned)c); return 0; }
```

**Expected**: gcc `error: character not encodable in a single code unit`; clang `error: character too large for enclosing character literal type`.

**Got**: ftlc compile rc=0, run rc=0, prints `f600` (low 16 bits of 0x1F600).

**Repro files**: `repro_char16_surrogate.cpp` (minimal), probe `ext_char16_surrogate.cpp`.

**Dedup**: see dedup-search.txt — DIFF-2 has no duplicate; DIFF-1 is known #16/#1215.
