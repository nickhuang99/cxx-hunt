# Issue draft — P2591R5: ftlc only implements `string + string_view` for `char`; wide/UTF `basic_string<C> + basic_string_view<C>` rejected

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — snapshot 1274 issues, no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept.
**类别**: std library / <string> P2591R5 operator+ coverage.

## Minimal repro (min.cpp)
```cpp
#include <string>
#include <string_view>
int main() {
  std::wstring ws = L"W";
  std::wstring_view wsv = L"V";
  std::wstring r = ws + wsv;   // P2591R5: operator+(basic_string<C,T,A>, basic_string_view<C,T>)
  return (int)r.size();
}
```
Same failure for `std::u16string + std::u16string_view` and `std::u32string + std::u32string_view`; the `char` form (`std::string + std::string_view`, `string_view + string`) works.

## Expected (gcc 16.2.0, clang 23.1.7 with gcc16 headers)
cc=0; runtime rc=2 (size of L"WV").

## Got (ftlc 0.5.5)
```
min.cpp:8:23: error: invalid operands 'std::wstring' and '__ftl_ustring_view<wchar_t>' to binary 'operator+'
```
Source cause (04df8fc): `src/rt/prelude/streambuf.hpp:434` declares friends only for `basic_string` ± `basic_string`; the P2591R5 `basic_string <op> string-view-like` overloads exist for `char` only (via the `string_view`/`string` specialisation path in `array_optional.hpp`), and nothing is declared for `__ftl_ustring_view<C>` in `streambuf.hpp`.

## Standard
P2591R5 "Concatenation of strings and string views" (C++26); [string.concatenate]: `operator+(const basic_string<charT,...>&, basic_string_view<charT,...>)` etc., for any charT. cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/operator+.html`.
