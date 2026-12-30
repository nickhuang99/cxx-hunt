# issue-draft — std::basic_string: the conversion member `operator basic_string_view` cannot be
#   NAMED (`s.operator std::string_view()` / `&std::string::operator std::string_view`),
#   ftlc reports "no member named 'operator' in 'std::string'"

## status
NEW — candidate, no duplicate found in GitHub search (see dedup-search.txt). HP to review before filing.

## Version
- ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
- source snapshot HEAD 04df8fc49ed8 (`/tmp/rysana-os-ftlc-04df8fc`)
- gcc 16.2.0 (libstdc++ 16), clang 23.1.7 (libstdc++ 11)
- `-std=c++17 -O0`, all three

## minimal repro (repro_min.cpp, in this folder)
```cpp
#include <string>
#include <string_view>
int main() {
    std::string s = "abc";
    auto p = &std::string::operator std::string_view;   // named conversion member
    return p ? 0 : 1;
}
```

## three-way result (-std=c++17 -O0)
| compiler | compile rc | run rc | note |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | accepts, `p` usable |
| clang 23.1.7 | 0 | 0 | accepts |
| ftlc 0.5.5 | **1** | — | `repro_min.cpp:5:28: error: no member named 'operator' in 'std::string'` (note: 1 follow-on error suppressed) |

ftlc error text (verbatim):
```
repro_min.cpp:5:28: error: no member named 'operator' in 'std::string'
  5 │     auto p = &std::string::operator std::string_view;   // named conversion member
    │                            ^^^^^^^^
    note: 1 follow-on error suppressed
```

The same error comes from the direct named call `std::string_view sv = s.operator std::string_view();`
(the batch case.cpp, line 6) and from the wide form
`std::wstring_view wsv = w.operator std::wstring_view();` (error text:
`no member function named 'operator struct __ftl_ustring_view<wchar_t,char_traits<wchar_t>>' in 'std::basic_string<wchar_t>'`).

## what DOES work (probe_named_form.cpp, in this folder) — scope of the defect
The conversion itself is present: implicit conversion `std::string_view v = s;`, `static_cast<std::string_view>(s)`
and `std::wstring_view wv = static_cast<std::wstring_view>(w);` compile and run identically on all three
(output `abcabc141`, rc=0, ftlc_cc=0). What fails is naming the conversion member in an
id-expression / member-pointer: the name `operator basic_string_view` (and `operator std::string_view`) is
not found on `std::string` at all.

Isolation probes run in the sandbox (same ftlc, `-std=c++17 -O0`):
- `struct A { operator int() const { return 1; } }; auto p = &A::operator int;` → ftlc **accepts** (rc=0)
  → `&Class::operator T` works for user classes; the defect is specific to the std::string type's
  membership table / declared conversion member name.
- `struct B { operator std::string_view() const { return "x"; } }; auto p = &B::operator std::string_view;`
  → ftlc accepts (rc=0).
- `std::string s; auto p = &std::string::operator bool;` → ftlc rejects with the same
  `no member named 'operator' in 'std::string'` (so any named conversion operator lookup on
  `std::string` hits it).

## standard / cppreference basis
- cppreference local page `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/operator_basic_string_view.html`:
  `operator std::basic_string_view<CharT, Traits>() const noexcept;` (since C++17)
  and the Notes example uses implicit conversion (`std::string_view cppstr_v = cppstr;`) — but the member
  exists by that name and [class.conv.fct] allows naming a conversion function
  (`s.operator std::string_view()`, `&std::string::operator std::string_view`), which both reference
  compilers accept.
- The feature-test macro `__cpp_lib_string_view` is defined by ftlc as `201606L` (not the 201803L of
  gcc/clang); value difference is known #701 territory (no separate issue for the macro).

## ftlc root cause (source snapshot 04df8fc49ed8)
- `src/rt/prelude/alloc_containers.hpp:1406-1506` — the class `__ftl_astring<C, Tr, A>` declares its
  conversion member as `operator __sv() const noexcept { return __sv(data(), __n); }` (line 1506) where
  `using __sv = basic_string_view<C, Tr>` (line 1299) and `template <class C, class Tr = char_traits<C>>
  using basic_string_view = string_view;` (`array_optional.hpp:316`). It is written as a hidden
  internal-name conversion and the compiler's lookup of the **name** `operator std::string_view` /
  `operator basic_string_view` on `std::string` does not find it — while the implicit / `static_cast` path
  does (proof above). This is a name-lookup gap in the `__ftl_astring` member table, not an absent feature.

## not claimed / not tested
- Under `-std=c++20` ftlc also rejects the named form (checked: same error) — gcc/clang accept there too.
- Conversion via CTAD `std::string_view v{s}` is not affected.
