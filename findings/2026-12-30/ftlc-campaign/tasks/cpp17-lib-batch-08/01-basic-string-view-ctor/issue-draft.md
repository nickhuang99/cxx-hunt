# issue-draft — std::string_view: the C++20 It/End constructor and the C++23 range constructor
#   are accepted under -std=c++17 (version gate missing)

## status
NEW — candidate, no duplicate found in GitHub search (see dedup-search.txt). HP to review before filing.
Same family as #1233 (pair-from-tuple C++23 ctor leaks into C++17) and #1329 (constexpr complex) — different feature.

## Version
- ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
- source snapshot HEAD 04df8fc49ed8 (`/tmp/rysana-os-ftlc-04df8fc`)
- gcc 16.2.0, clang 23.1.7 (libstdc++ 11)
- `-std=c++17 -O0`, all three

## minimal repro (case.cpp / repro_min.cpp, in this folder)
```cpp
#include <string_view>
int main() {
    const char a[] = "abcdef";
    std::string_view v(a, a + 4);     // cppreference (5) template<class It, class End>: since C++20 (P1391R4)
    return static_cast<int>(v.size());
}
```
Second form (`leak_range.cpp`, cppreference (6), since C++23 P1989R2):
```cpp
#include <string_view>
struct R { const char* p = "hello"; const char* begin() const { return p; } const char* end() const { return p + 5; } };
int main() {
    R r;
    std::string_view v(r);            // template<class R> explicit basic_string_view(R&&): since C++23
    return static_cast<int>(v.size());
}
```

## three-way result (-std=c++17 -O0)
| compiler | case.cpp (It/End) | leak_range.cpp (range R) | note |
|---|---|---|---|
| gcc 16.2.0 | cc=1 | cc=1 | `error: invalid conversion from 'const char*' to 'std::basic_string_view<char>::size_type'` |
| clang 23.1.7 | cc=1 | cc=1 | `error: no matching constructor for initialization of 'std::string_view'` |
| ftlc 0.5.5 | **cc=0**, run=4 | **cc=0**, run=5 | accepted, compiles and runs |

Mode sweep (ftlc): both files compile with rc=0 under `-std=c++11 / c++14 / c++17 / c++20 / c++23` — i.e. no
standard-version gating at all. gcc/clang: It/End accepted only from c++20, range ctor only from c++23.

Positive control: the C++17-legal constructors (1)-(4) (`probe_positive.cpp`) behave identically on all
three (cc=0, identical stdout md5 453e49ebd5f8cb12b2cb112644d55f47) — the feature itself is present,
only the version gate is wrong.

## standard / cppreference basis
Local page `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/basic_string_view.html`:
- (1)-(4) "(since C++17)": default / copy / (const CharT*, size_type) / (const CharT*)
- (5) `template <class It, class End> constexpr basic_string_view(It first, End last);` — **(since C++20)** (P1391R4)
- (6) `template <class R> constexpr explicit basic_string_view(R&& r);` — **(since C++23)** (P1989R2)
- (7) `constexpr basic_string_view(std::nullptr_t) = delete;` — (since C++23)
Under `-std=c++17` only (1)-(4) exist, so both `case.cpp` and `leak_range.cpp` are ill-formed in C++17.

## ftlc root cause (source snapshot 04df8fc49ed8)
`src/rt/prelude/array_optional.hpp:205-208` declares both extra templates unconditionally on
`class string_view`:
```
  template <class It, class End> requires __ftl_sv_iter<It, End, char>
  constexpr string_view(It f, End l) : __p(to_address(f)), __n(l - f) {}
  template <class R> requires __ftl_sv_from_range<R, char, string_view, string>
  constexpr explicit string_view(R&& r) : __p(__ftl_sv_rdata(r)), __n(__ftl_sv_rsize(r)) {}
```
(concepts at lines 183-190). No `#if __cplusplus >= 202002L` / `>= 202302L` gating, and the front-end
does not hide them per `-std=` — so they leak into `-std=c++17` (and c++11/c++14).

## related FTM note (not part of the issue)
`__cpp_lib_string_view` is 201606L on ftlc vs 201803L on gcc/clang, and `__cpp_lib_string_udls` is
undefined on ftlc — known #701 class (FTM macro values), no separate issue.
