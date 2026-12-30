# issue-draft · 04-format-check-dynamic-spec — ftlc 0.5.5: basic_format_parse_context missing P2757R3 check_dynamic_spec / check_dynamic_spec_integral / check_dynamic_spec_string

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_check_dynamic_spec.cpp`)
```cpp
#include <format>
#include <string_view>
int main(){ std::basic_format_parse_context<char> ctx(std::basic_string_view<char>("{}")); ctx.check_dynamic_spec_integral(0); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_check_dynamic_spec.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0 ("ok").
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "no member function named check_dynamic_spec_integral in std::basic_format_parse_context<char>" (and check_dynamic_spec / check_dynamic_spec_string absent).

## Expected (标准依据)
ISO C++26 [format.parse.ctx] / P2757R3: template<class... Args> constexpr void check_dynamic_spec(size_t id) noexcept; constexpr void check_dynamic_spec_integral(size_t id) noexcept; constexpr void check_dynamic_spec_string(size_t id) noexcept.

## Dedup
See `dedup-search.txt` in this folder.
