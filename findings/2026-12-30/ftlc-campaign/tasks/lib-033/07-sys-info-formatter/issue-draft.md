# issue-draft — C++20: std::formatter<std::chrono::sys_info> / std::formatter<std::chrono::local_info> missing ("incomplete type std::tuple_size<std::chrono::sys_info>")

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

ftlc declares `sys_info` / `local_info` in its chrono prelude but its std::formatter<std::chrono::sys_info> (std::format("{}", sys_info{})) is missing; gcc 16.2.0 and clang 23.1.7 accept the program, ftlc rejects it.

## Reproduction

Affected batch pages: lib-032/02-local-info-formatter, lib-033/07-sys-info-formatter (each dir has `repro_min.cpp`).

```cpp
// C++20 [time.format] std::formatter<std::chrono::sys_info> is required
#include <chrono>
#include <format>
#include <string>
int main(){ std::chrono::sys_info si{}; std::string s = std::format("{}", si); return 0; }
```

## Observed

- gcc 16.2.0: cc=0, runs
- clang 23.1.7 (gcc16 libstdc++ headers): cc=0, runs, same stdout md5
- ftlc 0.5.5: cc=1 — `error: incomplete type 'std::tuple_size<std::chrono::sys_info>' ... failing library code: 'tuple_size_v<T> == 2'`
- independent probes in the session sandbox (/tmp/probe-ftlc/r r1.cpp..r4.cpp) reproduce all four cases.

## Why

ftlc declares sys_info / local_info but has no std::formatter specializations for them [time.format]; instantiating std::format("{}", si) falls into a generic formatter path that requires tuple_size<sys_info>. gcc 16.2.0 / clang 23.1.7 compile and print the same string.

## Dedup

`dedup-search.txt` -> 0 matching issues (sys_info / local_info absent from the tracker); NEW candidate.
