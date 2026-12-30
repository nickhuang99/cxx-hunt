# issue-draft — C++11: ftlc accepts C++14 std::tuple_size_v (newer-standard library leak)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

## Summary

`std::tuple_size_v` is a C++14 library entity ([C++14]). Under `-std=c++11`, gcc 16.2.0 and clang 23.1.7 both reject the program, while ftlc 0.5.5 accepts and compiles it — the standard-version gate for this library entity is missing (family: newer-standard library leak, cf. #1365/#1373/#1383/#1494).

## Reproduction (`repro_min.cpp`)

```cpp
// std::tuple_size_v is C++14 ([tuple.helper] / N3546) — not available in -std=c++11
#include <tuple>
#include <cstdio>
int main(){ printf("%zu\n", std::tuple_size_v<std::tuple<int,int>>); return 0; }
```

## Observed

- gcc 16.2.0: rejects (`-std=c++11`)
- clang 23.1.7: rejects (`-std=c++11`)
- ftlc 0.5.5: accepts and runs

## Expected

Diagnostic (rejection) under `-std=c++11`; entity only available from C++14 onwards.

## Dedup

See `dedup-search.txt` — no individual issue for this exact entity; family #1365/#1373/#1383/#1494 exists.

## Evidence

`result.txt` (three-way compile/run) in this directory.
