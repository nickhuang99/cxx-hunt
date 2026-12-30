# 10-quoted — 支持

**Feature**: std::quoted (FTM)* — N3654
**Why introduced**: N3654 adds the std::quoted manipulator in <iomanip> to round-trip strings containing delimiters/escapes through text streams (insert delimiter and escape inside, parse them back on extraction).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/quoted.html

## 穿透性用例 (case.cpp)
- output escaping of delimiter+escape inside the payload; input round-trip; empty string; custom delimiter/escape ('|','#'); escaped delimiter/escape sequences on input; const char* and mutable string overloads; print all intermediate strings.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `7e0d46b9b08fac4aec4411fbd277167f` |

Stdout (all three, case.cpp): `out1=["a\"b\\c d"] rt=1 empty_out=[""] empty_ok=1 c3=[|p#|q|] c3ok=1 in4=[x"y\z] c5=["plain"] c6=["mutable"]`

**Verdict: 支持** — case.cpp agrees on all three (cc=0, run=0, md5 7e0d46b9): std::quoted output/input round-trips, custom delimiters and all overloads behave identically.

FTM: `__cpp_lib_quoted_string_io`: ftlc 201304L, gcc 201304L, clang 201304 (no L) — same value.
