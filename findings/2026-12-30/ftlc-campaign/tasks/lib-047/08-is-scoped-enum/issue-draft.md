# issue-draft — C++17: ftlc accepts C++23 std::is_scoped_enum (newer-standard library leak)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

## Summary

`std::is_scoped_enum` is a C++23 library entity ([C++23]). Under `-std=c++17`, gcc 16.2.0 and clang 23.1.7 both reject the program, while ftlc 0.5.5 accepts and compiles it — the standard-version gate for this library entity is missing (family: newer-standard library leak, cf. #1365/#1373/#1383/#1494).

## Reproduction (`repro_min.cpp`)

```cpp
// std::is_scoped_enum is C++23 ([meta.unary.prop] / P1048R1) — not available in -std=c++17
#include <type_traits>
#include <cstdio>
enum class E { A };
int main(){ printf("%d\n", (int)std::is_scoped_enum<E>::value); return 0; }
```

## Observed

- gcc 16.2.0: rejects (`-std=c++17`)
- clang 23.1.7: rejects (`-std=c++17`)
- ftlc 0.5.5: accepts and runs

## Expected

Diagnostic (rejection) under `-std=c++17`; entity only available from C++23 onwards.

## Dedup

See `dedup-search.txt` — no individual issue for this exact entity; family #1365/#1373/#1383/#1494 exists.

## Evidence

`result.txt` (three-way compile/run) in this directory.
