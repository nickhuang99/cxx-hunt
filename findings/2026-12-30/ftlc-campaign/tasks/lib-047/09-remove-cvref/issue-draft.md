# issue-draft — C++17: ftlc accepts C++20 std::remove_cvref_t (newer-standard library leak)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

## Summary

`std::remove_cvref_t` is a C++20 library entity ([C++20]). Under `-std=c++17`, gcc 16.2.0 and clang 23.1.7 both reject the program, while ftlc 0.5.5 accepts and compiles it — the standard-version gate for this library entity is missing (family: newer-standard library leak, cf. #1365/#1373/#1383/#1494).

## Reproduction (`repro_min.cpp`)

```cpp
// std::remove_cvref_t is C++20 ([meta.trans.other] / P0550R2) — not available in -std=c++17
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same<std::remove_cvref_t<const int&>, int>::value); return 0; }
```

## Observed

- gcc 16.2.0: rejects (`-std=c++17`)
- clang 23.1.7: rejects (`-std=c++17`)
- ftlc 0.5.5: accepts and runs

## Expected

Diagnostic (rejection) under `-std=c++17`; entity only available from C++20 onwards.

## Dedup

See `dedup-search.txt` — no individual issue for this exact entity; family #1365/#1373/#1383/#1494 exists.

## Evidence

`result.txt` (three-way compile/run) in this directory.
