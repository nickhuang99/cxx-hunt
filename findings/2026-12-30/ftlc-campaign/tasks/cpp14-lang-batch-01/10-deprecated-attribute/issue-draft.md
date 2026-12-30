# issue draft · [[deprecated]] argument constraints not enforced (non-string and multi-argument forms accepted)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (also c++17/20/23)

**Minimal reproducer 1** (`min_deprecated_two_args.cpp`):
```cpp
[[deprecated("a", "b")]] int f() { return 0; }
int main() { return f(); }
```
ftlc: cc=0 (deprecation warning with message `a`, second argument ignored), run rc=0.

**Minimal reproducer 2** (`min_deprecated_nonstring.cpp`):
```cpp
[[deprecated(1)]] int f() { return 0; }
int main() { return f(); }
```
ftlc: cc=0 (only a deprecation warning), run rc=0.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: both reject, cc=1.
- gcc: `error: wrong number of arguments specified for 'deprecated' attribute` / `error: deprecated message is not a string`
- clang: `error: 'deprecated' attribute takes no more than 1 argument` / `error: expected string literal as argument of 'deprecated' attribute`

**Standard / cppreference citation**:
- ISO C++14 [dcl.attr.deprecated]/1: attribute-token `deprecated`, form `[[ deprecated ]]` or `[[ deprecated ( string-literal ) ]]`; other forms violate [dcl.attr.grammar] (ill-formed, diagnostic required).
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/deprecated.html`: Syntax `[[deprecated]] (1)` / `[[deprecated( string-literal )]] (2)`.

**Positive check**: `case.cpp` (deprecated function/struct/enum/member/member function/typedef, with and without message) compiles and runs identically on all three (rc 0, stdout `r=28`, md5 821d52f6188a97fa9b149fb5de494c8a); `__has_cpp_attribute(deprecated)` = 201309 on all three.

**Dedup search** (GitHub API repo:rysana-os/ftlc + author:nickhuang99, 2026-12-30; see dedup-search.txt):
- `deprecated attribute`, `deprecated attribute argument`, `deprecated takes`, `deprecated message string` → 0 hits.
- `author:nickhuang99 deprecated` → #1297 (string::reserve deprecated overload), #1218 (dynamic exception spec), #1235 (is_literal_type) — none related.
- No duplicate.
