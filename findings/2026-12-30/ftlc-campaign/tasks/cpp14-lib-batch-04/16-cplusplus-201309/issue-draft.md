# issue-draft — __cplusplus is 202302L under -std=c++14 (DOCUMENTED by design, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++14 -O0`

## DIFF
`min_cplusplus.cpp`: gcc 16.2.0 / clang 23.1.7 print `__cplusplus=201402`; ftlc prints `__cplusplus=202302`.
The three 201309L FTMs (`__cpp_sized_deallocation`, `__cpp_lib_complex_udls`, `__cpp_lib_is_null_pointer`) are
201309L on all three.

## Status
docs/differences.md:33-35 + issue #16 (closed, jrysana: By design: FTLC compiles C++ as C++23 today).
Same family as #1329/#1330/#1332/#1233. **No new issue.**
