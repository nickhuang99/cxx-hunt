# issue draft · NO NEW ISSUE — DIFF is known #16 (u8R literal typed char8_t)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Flags**: `-std=c++11 -O0`

**Positive case**: `case.cpp` is accepted by all three compilers with byte-identical output (md5 165ca39d4c4e332790ff2fc80875a8ec): escapes preserved, custom delimiter with `)"` inside, multi-line raw, empty raw, concatenation with ordinary literals. Negative probes rejected by all three: delimiter with space (`ext_delim_bad_char.cpp`), delimiter 17 chars (`ext_delim_too_long.cpp`), unterminated raw (`ext_unterminated.cpp`). Accepted with identical output: `ext_paren_depth.cpp` (len 8), `ext_wide_raw.cpp` (`8 110`), `ext_wide_raw2.cpp` (`12 6`).

**The only DIFF is `u8R"(hi)"` under `-std=c++11`**:

```cpp
// repro_u8raw_ptr.cpp
#include <cstdio>
int main(){ const char* p = u8R"(hi)"; printf("%zu %d\n", sizeof(u8R"(hi)"), (int)p[0]); return 0; }
```

gcc 16.2 / clang 23.1.7: cc=0, run output `3 104` (`u8R"(hi)"` is `const char[3]` in C++11/14/17).
ftlc 0.5.5: cc=1 `error: cannot convert 'u8R' from 'const char8_t[3]' to 'const char*'`; `ext_u8raw_type.cpp` shows `decltype(s[0])` is `char8_t` under ftlc.

Same root cause as **known #16** ("C++17 treats a UTF-8 literal as char8_t instead of char", closed 2026-12-26 by design) and open **#1215**. Per batch constraint: not re-opened, no new issue. Dedup record in `dedup-search.txt`.
