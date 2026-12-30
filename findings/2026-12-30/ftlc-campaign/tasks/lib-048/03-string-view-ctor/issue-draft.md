# issue-draft — C++14: ftlc accepts C++17 std::string_view::string_view (newer-standard library leak)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)

## Summary

`std::string_view::string_view` is a C++17 library entity ([C++17]). Under `-std=c++14`, gcc 16.2.0 and clang 23.1.7 both reject the program, while ftlc 0.5.5 accepts and compiles it — the standard-version gate for this library entity is missing (family: newer-standard library leak, cf. #1365/#1373/#1383/#1494).

## Reproduction (`repro_min.cpp`)

```cpp
// std::basic_string_view is C++17 ([string.view] / N3921) — not available in -std=c++14
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu\n", sv.size()); return 0; }
```

## Observed

- gcc 16.2.0: rejects (`-std=c++14`)
- clang 23.1.7: rejects (`-std=c++14`)
- ftlc 0.5.5: accepts and runs

## Expected

Diagnostic (rejection) under `-std=c++14`; entity only available from C++17 onwards.

## Dedup

See `dedup-search.txt` — no individual issue for this exact entity; family #1365/#1373/#1383/#1494 exists.

## Evidence

`result.txt` (three-way compile/run) in this directory.
