# issue-draft — C++20: std::chrono::operator<< for sys_info / local_info is missing (rejects-valid)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

ftlc declares `sys_info` / `local_info` in its chrono prelude but its std::chrono::operator<<(std::ostream&, const sys_info&) / operator<<(std::ostream&, const local_info&) is missing; gcc 16.2.0 and clang 23.1.7 accept the program, ftlc rejects it.

## Reproduction

Affected batch pages: lib-032/01-local-info-operator-ltlt, lib-033/06-sys-info-operator-ltlt (each dir has `repro_min.cpp`).

```cpp
// C++20 [chrono.sysinfo.observers] operator<<(ostream&, const sys_info&) is required
#include <chrono>
#include <sstream>
int main(){ std::chrono::sys_info si{}; std::ostringstream os; os << si; return 0; }
```

## Observed

- gcc 16.2.0: cc=0, runs
- clang 23.1.7 (gcc16 libstdc++ headers): cc=0, runs, same stdout md5
- ftlc 0.5.5: cc=1 — `error: invalid operands 'std::ostringstream' and 'std::chrono::sys_info' to binary 'operator<<'`
- independent probes in the session sandbox (/tmp/probe-ftlc/r r1.cpp..r4.cpp) reproduce all four cases.

## Why

ftlc's chrono prelude declares struct sys_info (src/rt/prelude/chrono.hpp:1071) and struct local_info (:1078) but never defines the required stream-insertion operators [chrono.sysinfo.observers]. gcc 16.2.0 and clang 23.1.7 (gcc16 libstdc++ headers) accept and print `[1970-01-01 00:00:00,...]`.

## Dedup

`dedup-search.txt` -> 0 matching issues (sys_info / local_info absent from the tracker); NEW candidate.
