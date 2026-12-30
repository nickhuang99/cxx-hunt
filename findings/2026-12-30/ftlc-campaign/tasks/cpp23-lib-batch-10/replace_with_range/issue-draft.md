# Issue draft — std::basic_string::*_range rejects a std::ranges::subrange argument

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub search 0 duplicate, local 1274-issue snapshot 0 duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept the code.
**类别**: std library / `<string>` — container-compatible-range argument check in `string_method` (sema_library.cpp).
**本目录 repro**（同根因 6 处：basic_string-assign_range / basic_string-replace_with_range / basic_string-append_range / assign_range / append_range / replace_with_range）:

```cpp
#include <string>
#include <ranges>
#include <cstdio>
int main(){
  std::string src = "0123456", s = "abcdef";
  s.replace_with_range(s.begin()+1, s.begin()+3, std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s\n", s.c_str());
}
```

**Expected** (gcc 16.2.0, clang 23.1.7): cc=0, run_rc=0, stdout as shown above.
**Got** (ftlc 0.5.5): cc=1
```
replace_with_range/repro_min.cpp:6:4: error: no matching function: the argument has no implicit convers
```
**Root cause (read from ftlc source)**: `src/front/sema_library.cpp:203-207` — `Parser::string_arg()` treats ANY class argument that has an `explicit operator string_view` / `explicit operator std::string` member as a string argument candidate, and when `kinds == StrArg::Str` and conversion is not implicit it emits `soft_error(loc, "no matching function: the argument has no implicit conversion to a string")`. `std::ranges::subrange` has `explicit operator string_view()` (`src/rt/prelude/ranges.hpp:3610` and `:985`), so `s.assign_range(subrange)` is rejected even though `assign_range` is a class template `template <class R> ... assign_range(R&& r)`. By contrast `std::vector<char>` / `std::array<char,N>` / iota view (no such conversion operator) are accepted and produce correct output.
**Also observed**: `std::wstring::assign_range(wstring_view)` fails with `no member function named 'assign_range' in 'std::basic_string<wchar_t>'` (separate issue, see basic_string-append_range issue-draft).
