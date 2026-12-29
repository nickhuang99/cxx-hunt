# issue draft · template-template argument kind mismatch accepted (non-type template for template<class> parameter)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++17 -O0`

**Minimal reproducer** (`min_kind_mismatch.cpp`):
```cpp
template <int> struct SI {};
template <template <class> class P> struct X {};
X<SI> x;
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++17 -O0 min_kind_mismatch.cpp -o /tmp/x; echo $?` → `0`, no diagnostic; `/tmp/x` exits 0.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++17 -O0)**:
- gcc: `error: type/value mismatch at argument 1 in template parameter list for 'template<template<class> class P> struct X'` (cc=1)
- clang: `error: template argument for non-type template parameter must be an expression` (cc=1)

**Got (ftlc 0.5.5)**: compile rc=0, no diagnostic. When the class is actually instantiated (`X<SI>::tag()` using `P<int>::id()`), ftlc then reports `error: expected '(' but found '>'` with `note: in instantiation of 'X<tt:SI@0>::tag'` — i.e. the template-template argument kind check is missing at binding time, the failure only surfaces later on use.

**Standard / cppreference citation**:
- ISO C++17 [temp.arg.template]/1-2: the argument of a template-template parameter must be a template with matching kind (a template<class> parameter accepts a type template, not a template<int>).
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html` "Template template arguments": `template <int> struct SI {}; template <template <auto> class> void FA(); FA<SI>(); // Error`, and the type/value mismatch example.

**Note**: P0522R0 relaxed matching works identically on all three in `-std=c++17` (X<B>, X<C>, takes_one<B>, Z<D> all accepted, md5 87069a677b8b7711b75e68399524a043) — so this is not a P0522 gap but a missing kind check.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30):
- `template template argument` → 105 hits; scanned top hits: #54 (alias template in parameter list), #374 (static member variable template specialization), #1180 (decltype-in-template array param), #1141 (C++23 subtract_with_carry_engine) — none about type/value kind mismatch.
- `template template parameter` → 76 hits; top hits #677, #54, #1180, #1141, #374, #398, #92 — none related.
- `template template argument match` → 18 hits — unrelated (#1181, #1046, #1072, #271, #349 …).
- `type/value mismatch` → 0 hits; `type/value mismatch template template` → 0 hits.
- Closest open issue: **#421 "Lazy parsing of templates inherently accepts invalid code"** — different construct; not a duplicate.
