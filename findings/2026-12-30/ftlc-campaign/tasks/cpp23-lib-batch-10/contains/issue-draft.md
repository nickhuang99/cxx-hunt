# Issue draft — std::basic_string::contains(int / 0 / 0L) accepted by ftlc (ambiguous overload in C++23)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub/local 1274 issues: no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 reject the code.
**类别**: std library / `<string>` — overload resolution of `basic_string::contains` (P1679R3).

### repro_min.cpp
```cpp
#include <string>
#include <cstdio>
int main(){ std::string s = "abc"; std::printf("%d\n", (int)s.contains(0L)); }
```

**Expected** (gcc 16.2.0: `error: call of overloaded 'contains(int)' is ambiguous`; clang 23.1.7: `error: call to member function 'contains' is ambiguous`): cc=1.
**Got** (ftlc 0.5.5): cc=0, run ftlc  rc=0 md5=897316929176464ebc9ad085f31e7284 out='0\n' — silently treats the integer as `CharT` (0) instead of reporting the ambiguity.

**Root cause (read from ftlc source)**: `string_arg()`/`string_member_kind()` in `src/front/sema_library.cpp:765-783` classify the argument kinds heuristically (`StrArg::Any` for a 1-arg `contains`), and `contains` is dispatched through `string_method()` instead of real overload resolution between `contains(CharT)` and `contains(const CharT*)` — so an integer argument that is both a `CharT` conversion and a null pointer constant is never diagnosed as ambiguous. The `std::string_view::contains(0)` form IS correctly reported ambiguous by ftlc (measured: ftlc cc=1 `call to 'contains' is ambiguous`), showing the gap is specific to `basic_string`.
